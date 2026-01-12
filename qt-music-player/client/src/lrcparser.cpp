/**
 * LrcParser Implementation
 * Parses LRC format lyrics files
 */

#include "lrcparser.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <algorithm>

LrcParser::LrcParser(QObject *parent)
    : QObject(parent)
    , m_offset(0)
{
}

LrcParser::~LrcParser()
{
}

bool LrcParser::parse(const QString& lrcContent)
{
    clear();
    
    if (lrcContent.isEmpty()) {
        emit parseError("歌词内容为空");
        return false;
    }
    
    QStringList lines = lrcContent.split('\n', Qt::SkipEmptyParts);
    
    for (const QString& line : lines) {
        parseLine(line.trimmed());
    }
    
    sortLyrics();
    emit parsed();
    
    return !m_lyrics.isEmpty();
}

bool LrcParser::parseFile(const QString& filePath)
{
    QFile file(filePath);
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit parseError(QString("无法打开文件: %1").arg(file.errorString()));
        return false;
    }
    
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    QString content = stream.readAll();
    file.close();
    
    return parse(content);
}

void LrcParser::clear()
{
    m_lyrics.clear();
    m_metadata.clear();
    m_offset = 0;
}

QList<LyricLine> LrcParser::lyrics() const
{
    return m_lyrics;
}

int LrcParser::lineCount() const
{
    return m_lyrics.count();
}

bool LrcParser::isEmpty() const
{
    return m_lyrics.isEmpty();
}

QString LrcParser::title() const
{
    return m_metadata.value("ti", "");
}

QString LrcParser::artist() const
{
    return m_metadata.value("ar", "");
}

QString LrcParser::album() const
{
    return m_metadata.value("al", "");
}

QString LrcParser::author() const
{
    return m_metadata.value("by", "");
}

int LrcParser::offset() const
{
    return m_offset;
}

QMap<QString, QString> LrcParser::metadata() const
{
    return m_metadata;
}

void LrcParser::setOffset(int offsetMs)
{
    m_offset = offsetMs;
    emit offsetChanged(m_offset);
}

void LrcParser::adjustOffset(int deltaMs)
{
    m_offset += deltaMs;
    emit offsetChanged(m_offset);
}

int LrcParser::currentLineIndex(qint64 positionMs) const
{
    if (m_lyrics.isEmpty()) {
        return -1;
    }
    
    qint64 adjustedPosition = positionMs + m_offset;
    
    // Binary search for the current line
    int low = 0;
    int high = m_lyrics.count() - 1;
    int result = -1;
    
    while (low <= high) {
        int mid = (low + high) / 2;
        
        if (m_lyrics[mid].time <= adjustedPosition) {
            result = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    return result;
}

LyricLine LrcParser::lineAt(int index) const
{
    if (index >= 0 && index < m_lyrics.count()) {
        return m_lyrics.at(index);
    }
    return LyricLine{0, ""};
}

QString LrcParser::textAt(qint64 positionMs) const
{
    int index = currentLineIndex(positionMs);
    if (index >= 0) {
        return m_lyrics.at(index).text;
    }
    return QString();
}

QString LrcParser::formatTime(qint64 ms)
{
    int totalSeconds = ms / 1000;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    int hundredths = (ms % 1000) / 10;
    
    return QString("[%1:%2.%3]")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'))
        .arg(hundredths, 2, 10, QChar('0'));
}

qint64 LrcParser::parseTime(const QString& timeStr)
{
    // Parse [mm:ss.xx] or [mm:ss:xx] format
    QRegularExpression re("(\\d{2}):(\\d{2})[.:]?(\\d{2,3})?");
    QRegularExpressionMatch match = re.match(timeStr);
    
    if (match.hasMatch()) {
        int minutes = match.captured(1).toInt();
        int seconds = match.captured(2).toInt();
        int ms = 0;
        
        if (match.lastCapturedIndex() >= 3 && !match.captured(3).isEmpty()) {
            QString msStr = match.captured(3);
            ms = msStr.toInt();
            
            // Handle 2-digit vs 3-digit milliseconds
            if (msStr.length() == 2) {
                ms *= 10;
            }
        }
        
        return (minutes * 60 + seconds) * 1000 + ms;
    }
    
    return 0;
}

QString LrcParser::toLrcString() const
{
    QString result;
    
    // Write metadata
    for (auto it = m_metadata.constBegin(); it != m_metadata.constEnd(); ++it) {
        result += QString("[%1:%2]\n").arg(it.key(), it.value());
    }
    
    if (m_offset != 0) {
        result += QString("[offset:%1]\n").arg(m_offset);
    }
    
    result += "\n";
    
    // Write lyrics
    for (const LyricLine& line : m_lyrics) {
        result += formatTime(line.time) + line.text + "\n";
    }
    
    return result;
}

bool LrcParser::saveToFile(const QString& filePath) const
{
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    stream << toLrcString();
    file.close();
    
    return true;
}

bool LrcParser::isValidLrc(const QString& content)
{
    // Check for at least one time tag
    QRegularExpression timeTag("\\[\\d{2}:\\d{2}");
    return timeTag.match(content).hasMatch();
}

bool LrcParser::parseLine(const QString& line)
{
    if (line.isEmpty() || !line.startsWith('[')) {
        return false;
    }
    
    // Check for metadata tag like [ti:Title]
    QString key, value;
    if (parseMetadataTag(line, key, value)) {
        if (key == "offset") {
            m_offset = value.toInt();
        } else {
            m_metadata.insert(key, value);
        }
        return true;
    }
    
    // Parse time tags
    QRegularExpression timeTagRe("\\[(\\d{2}:\\d{2}[.:][\\d]{2,3})\\]");
    QRegularExpressionMatchIterator it = timeTagRe.globalMatch(line);
    
    QList<qint64> times;
    int lastEnd = 0;
    
    while (it.hasNext()) {
        QRegularExpressionMatch match = it.next();
        times.append(parseTimeTag(match.captured(1)));
        lastEnd = match.capturedEnd();
    }
    
    if (times.isEmpty()) {
        return false;
    }
    
    // Get the text after all time tags
    QString text = line.mid(lastEnd).trimmed();
    
    // Create lyric lines for each time tag
    for (qint64 time : times) {
        LyricLine lyricLine;
        lyricLine.time = time;
        lyricLine.text = text;
        m_lyrics.append(lyricLine);
    }
    
    return true;
}

qint64 LrcParser::parseTimeTag(const QString& tag) const
{
    return parseTime(tag);
}

bool LrcParser::parseMetadataTag(const QString& tag, QString& key, QString& value) const
{
    // Match [key:value]
    QRegularExpression re("^\\[([a-zA-Z]+):(.*)\\]$");
    QRegularExpressionMatch match = re.match(tag);
    
    if (match.hasMatch()) {
        key = match.captured(1).toLower();
        value = match.captured(2).trimmed();
        
        // Check if this is a metadata key (not a time tag)
        QStringList metadataKeys = {"ti", "ar", "al", "by", "offset", "re", "ve", "length"};
        if (metadataKeys.contains(key)) {
            return true;
        }
    }
    
    return false;
}

void LrcParser::sortLyrics()
{
    std::sort(m_lyrics.begin(), m_lyrics.end());
}
