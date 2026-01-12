#ifndef LRCPARSER_H
#define LRCPARSER_H

#include <QObject>
#include <QString>
#include <QList>
#include <QMap>

/**
 * @brief LyricLine - Represents a single lyric line with timestamp
 */
struct LyricLine {
    qint64 time;      // Time in milliseconds
    QString text;     // Lyric text
    
    bool operator<(const LyricLine& other) const {
        return time < other.time;
    }
};

/**
 * @brief LrcParser - Parses LRC format lyrics files
 * Supports standard LRC tags and enhanced LRC format
 */
class LrcParser : public QObject
{
    Q_OBJECT

public:
    explicit LrcParser(QObject *parent = nullptr);
    ~LrcParser();
    
    // Parsing
    bool parse(const QString& lrcContent);
    bool parseFile(const QString& filePath);
    void clear();
    
    // Lyrics data
    QList<LyricLine> lyrics() const;
    int lineCount() const;
    bool isEmpty() const;
    
    // Metadata
    QString title() const;
    QString artist() const;
    QString album() const;
    QString author() const;
    int offset() const;
    QMap<QString, QString> metadata() const;
    
    // Offset adjustment
    void setOffset(int offsetMs);
    void adjustOffset(int deltaMs);
    
    // Lookup
    int currentLineIndex(qint64 positionMs) const;
    LyricLine lineAt(int index) const;
    QString textAt(qint64 positionMs) const;
    
    // Time formatting
    static QString formatTime(qint64 ms);
    static qint64 parseTime(const QString& timeStr);
    
    // LRC generation
    QString toLrcString() const;
    bool saveToFile(const QString& filePath) const;
    
    // Validation
    static bool isValidLrc(const QString& content);

signals:
    void parsed();
    void parseError(const QString& error);
    void offsetChanged(int offset);

private:
    // Parse a single line
    bool parseLine(const QString& line);
    
    // Parse time tag [mm:ss.xx] or [mm:ss:xx]
    qint64 parseTimeTag(const QString& tag) const;
    
    // Parse metadata tag [ti:Title]
    bool parseMetadataTag(const QString& tag, QString& key, QString& value) const;
    
    // Sort lyrics by time
    void sortLyrics();

private:
    QList<LyricLine> m_lyrics;
    QMap<QString, QString> m_metadata;
    int m_offset;  // Global offset in milliseconds
};

#endif // LRCPARSER_H
