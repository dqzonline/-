#ifndef SONGITEM_H
#define SONGITEM_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QDateTime>

/**
 * @brief SongItem - Represents a song with all metadata
 */
class SongItem : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int id READ id WRITE setId NOTIFY idChanged)
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
    Q_PROPERTY(QString artist READ artist WRITE setArtist NOTIFY artistChanged)
    Q_PROPERTY(QString album READ album WRITE setAlbum NOTIFY albumChanged)

public:
    explicit SongItem(QObject *parent = nullptr);
    explicit SongItem(const QJsonObject& json, QObject *parent = nullptr);
    SongItem(const SongItem& other);
    ~SongItem();
    
    // Factory methods
    static SongItem* fromJson(const QJsonObject& json, QObject* parent = nullptr);
    QJsonObject toJson() const;
    
    // Properties
    int id() const;
    void setId(int id);
    
    int userId() const;
    void setUserId(int userId);
    
    QString title() const;
    void setTitle(const QString& title);
    
    QString artist() const;
    void setArtist(const QString& artist);
    
    QString album() const;
    void setAlbum(const QString& album);
    
    int duration() const;  // in seconds
    void setDuration(int duration);
    QString durationString() const;
    
    QString filePath() const;
    void setFilePath(const QString& path);
    
    QString fileName() const;
    void setFileName(const QString& name);
    
    qint64 fileSize() const;
    void setFileSize(qint64 size);
    QString fileSizeString() const;
    
    QString format() const;
    void setFormat(const QString& format);
    
    int bitrate() const;
    void setBitrate(int bitrate);
    
    int sampleRate() const;
    void setSampleRate(int rate);
    
    QString coverUrl() const;
    void setCoverUrl(const QString& url);
    
    int playCount() const;
    void setPlayCount(int count);
    void incrementPlayCount();
    
    QDateTime lastPlayed() const;
    void setLastPlayed(const QDateTime& dateTime);
    
    QDateTime createdAt() const;
    void setCreatedAt(const QDateTime& dateTime);
    
    bool hasLyrics() const;
    void setHasLyrics(bool has);
    
    // Display helpers
    QString displayTitle() const;
    QString displayArtist() const;
    QString displayAlbum() const;
    QString displayInfo() const;
    
    // Comparison
    bool operator==(const SongItem& other) const;
    bool operator!=(const SongItem& other) const;
    
    // Assignment
    SongItem& operator=(const SongItem& other);

signals:
    void idChanged(int id);
    void titleChanged(const QString& title);
    void artistChanged(const QString& artist);
    void albumChanged(const QString& album);
    void dataChanged();

private:
    int m_id;
    int m_userId;
    QString m_title;
    QString m_artist;
    QString m_album;
    int m_duration;
    QString m_filePath;
    QString m_fileName;
    qint64 m_fileSize;
    QString m_format;
    int m_bitrate;
    int m_sampleRate;
    QString m_coverUrl;
    int m_playCount;
    QDateTime m_lastPlayed;
    QDateTime m_createdAt;
    bool m_hasLyrics;
};

#endif // SONGITEM_H
