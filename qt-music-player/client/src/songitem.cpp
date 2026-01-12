/**
 * SongItem Implementation
 * Represents a song with all metadata
 */

#include "songitem.h"

SongItem::SongItem(QObject *parent)
    : QObject(parent)
    , m_id(0)
    , m_userId(0)
    , m_duration(0)
    , m_fileSize(0)
    , m_bitrate(0)
    , m_sampleRate(0)
    , m_playCount(0)
    , m_hasLyrics(false)
{
}

SongItem::SongItem(const QJsonObject& json, QObject *parent)
    : QObject(parent)
{
    m_id = json["id"].toInt();
    m_userId = json["user_id"].toInt();
    m_title = json["title"].toString();
    m_artist = json["artist"].toString();
    m_album = json["album"].toString();
    m_duration = json["duration"].toInt();
    m_filePath = json["file_path"].toString();
    m_fileName = json["file_name"].toString();
    m_fileSize = json["file_size"].toVariant().toLongLong();
    m_format = json["format"].toString();
    m_bitrate = json["bitrate"].toInt();
    m_sampleRate = json["sample_rate"].toInt();
    m_coverUrl = json["cover_url"].toString();
    m_playCount = json["play_count"].toInt();
    m_hasLyrics = json["has_lyrics"].toBool();
    
    if (json.contains("last_played") && !json["last_played"].isNull()) {
        m_lastPlayed = QDateTime::fromString(json["last_played"].toString(), Qt::ISODate);
    }
    
    if (json.contains("created_at") && !json["created_at"].isNull()) {
        m_createdAt = QDateTime::fromString(json["created_at"].toString(), Qt::ISODate);
    }
}

SongItem::SongItem(const SongItem& other)
    : QObject(other.parent())
{
    *this = other;
}

SongItem::~SongItem()
{
}

SongItem* SongItem::fromJson(const QJsonObject& json, QObject* parent)
{
    return new SongItem(json, parent);
}

QJsonObject SongItem::toJson() const
{
    QJsonObject json;
    json["id"] = m_id;
    json["user_id"] = m_userId;
    json["title"] = m_title;
    json["artist"] = m_artist;
    json["album"] = m_album;
    json["duration"] = m_duration;
    json["file_path"] = m_filePath;
    json["file_name"] = m_fileName;
    json["file_size"] = m_fileSize;
    json["format"] = m_format;
    json["bitrate"] = m_bitrate;
    json["sample_rate"] = m_sampleRate;
    json["cover_url"] = m_coverUrl;
    json["play_count"] = m_playCount;
    json["has_lyrics"] = m_hasLyrics;
    
    if (m_lastPlayed.isValid()) {
        json["last_played"] = m_lastPlayed.toString(Qt::ISODate);
    }
    if (m_createdAt.isValid()) {
        json["created_at"] = m_createdAt.toString(Qt::ISODate);
    }
    
    return json;
}

// Property getters and setters
int SongItem::id() const { return m_id; }
void SongItem::setId(int id) { m_id = id; emit idChanged(id); }

int SongItem::userId() const { return m_userId; }
void SongItem::setUserId(int userId) { m_userId = userId; }

QString SongItem::title() const { return m_title; }
void SongItem::setTitle(const QString& title) { m_title = title; emit titleChanged(title); }

QString SongItem::artist() const { return m_artist; }
void SongItem::setArtist(const QString& artist) { m_artist = artist; emit artistChanged(artist); }

QString SongItem::album() const { return m_album; }
void SongItem::setAlbum(const QString& album) { m_album = album; emit albumChanged(album); }

int SongItem::duration() const { return m_duration; }
void SongItem::setDuration(int duration) { m_duration = duration; }

QString SongItem::durationString() const
{
    int mins = m_duration / 60;
    int secs = m_duration % 60;
    return QString("%1:%2").arg(mins).arg(secs, 2, 10, QChar('0'));
}

QString SongItem::filePath() const { return m_filePath; }
void SongItem::setFilePath(const QString& path) { m_filePath = path; }

QString SongItem::fileName() const { return m_fileName; }
void SongItem::setFileName(const QString& name) { m_fileName = name; }

qint64 SongItem::fileSize() const { return m_fileSize; }
void SongItem::setFileSize(qint64 size) { m_fileSize = size; }

QString SongItem::fileSizeString() const
{
    if (m_fileSize < 1024) {
        return QString("%1 B").arg(m_fileSize);
    } else if (m_fileSize < 1024 * 1024) {
        return QString("%1 KB").arg(m_fileSize / 1024.0, 0, 'f', 1);
    } else if (m_fileSize < 1024 * 1024 * 1024) {
        return QString("%1 MB").arg(m_fileSize / (1024.0 * 1024.0), 0, 'f', 1);
    } else {
        return QString("%1 GB").arg(m_fileSize / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
    }
}

QString SongItem::format() const { return m_format; }
void SongItem::setFormat(const QString& format) { m_format = format; }

int SongItem::bitrate() const { return m_bitrate; }
void SongItem::setBitrate(int bitrate) { m_bitrate = bitrate; }

int SongItem::sampleRate() const { return m_sampleRate; }
void SongItem::setSampleRate(int rate) { m_sampleRate = rate; }

QString SongItem::coverUrl() const { return m_coverUrl; }
void SongItem::setCoverUrl(const QString& url) { m_coverUrl = url; }

int SongItem::playCount() const { return m_playCount; }
void SongItem::setPlayCount(int count) { m_playCount = count; }
void SongItem::incrementPlayCount() { m_playCount++; }

QDateTime SongItem::lastPlayed() const { return m_lastPlayed; }
void SongItem::setLastPlayed(const QDateTime& dateTime) { m_lastPlayed = dateTime; }

QDateTime SongItem::createdAt() const { return m_createdAt; }
void SongItem::setCreatedAt(const QDateTime& dateTime) { m_createdAt = dateTime; }

bool SongItem::hasLyrics() const { return m_hasLyrics; }
void SongItem::setHasLyrics(bool has) { m_hasLyrics = has; }

// Display helpers
QString SongItem::displayTitle() const
{
    return m_title.isEmpty() ? m_fileName : m_title;
}

QString SongItem::displayArtist() const
{
    return m_artist.isEmpty() ? "未知艺术家" : m_artist;
}

QString SongItem::displayAlbum() const
{
    return m_album.isEmpty() ? "未知专辑" : m_album;
}

QString SongItem::displayInfo() const
{
    return QString("%1 - %2").arg(displayTitle(), displayArtist());
}

// Comparison
bool SongItem::operator==(const SongItem& other) const
{
    return m_id == other.m_id;
}

bool SongItem::operator!=(const SongItem& other) const
{
    return !(*this == other);
}

// Assignment
SongItem& SongItem::operator=(const SongItem& other)
{
    if (this != &other) {
        m_id = other.m_id;
        m_userId = other.m_userId;
        m_title = other.m_title;
        m_artist = other.m_artist;
        m_album = other.m_album;
        m_duration = other.m_duration;
        m_filePath = other.m_filePath;
        m_fileName = other.m_fileName;
        m_fileSize = other.m_fileSize;
        m_format = other.m_format;
        m_bitrate = other.m_bitrate;
        m_sampleRate = other.m_sampleRate;
        m_coverUrl = other.m_coverUrl;
        m_playCount = other.m_playCount;
        m_lastPlayed = other.m_lastPlayed;
        m_createdAt = other.m_createdAt;
        m_hasLyrics = other.m_hasLyrics;
        emit dataChanged();
    }
    return *this;
}
