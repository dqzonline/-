#ifndef MUSICLIBRARY_H
#define MUSICLIBRARY_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QJsonArray>

#include "songitem.h"

/**
 * @brief MusicLibrary - Manages the user's music collection
 * Provides searching, filtering, and organization capabilities
 */
class MusicLibrary : public QObject
{
    Q_OBJECT

public:
    explicit MusicLibrary(QObject *parent = nullptr);
    ~MusicLibrary();
    
    // Song management
    void addSong(SongItem* song);
    void addSongs(const QList<SongItem*>& songs);
    void removeSong(int songId);
    void updateSong(int songId, const QJsonObject& data);
    void clear();
    
    // Loading from server
    void loadFromJson(const QJsonArray& songs);
    
    // Retrieval
    SongItem* getSong(int songId) const;
    SongItem* getSongByPath(const QString& filePath) const;
    QList<SongItem*> allSongs() const;
    int songCount() const;
    bool isEmpty() const;
    
    // Searching and filtering
    QList<SongItem*> search(const QString& query) const;
    QList<SongItem*> filterByArtist(const QString& artist) const;
    QList<SongItem*> filterByAlbum(const QString& album) const;
    QList<SongItem*> filterByFormat(const QString& format) const;
    
    // Sorting
    enum SortField {
        SortByTitle,
        SortByArtist,
        SortByAlbum,
        SortByDuration,
        SortByPlayCount,
        SortByDateAdded,
        SortByLastPlayed
    };
    
    void sort(SortField field, bool ascending = true);
    QList<SongItem*> sorted(SortField field, bool ascending = true) const;
    
    // Statistics
    int totalDuration() const;  // in seconds
    QString totalDurationString() const;
    qint64 totalSize() const;
    QString totalSizeString() const;
    QStringList artists() const;
    QStringList albums() const;
    
    // Recently played
    QList<SongItem*> recentlyPlayed(int limit = 10) const;
    QList<SongItem*> mostPlayed(int limit = 10) const;
    
    // Pagination info (from server)
    int currentPage() const;
    int totalPages() const;
    int totalCount() const;
    void setPageInfo(int current, int total, int count);

signals:
    void songAdded(SongItem* song);
    void songRemoved(int songId);
    void songUpdated(int songId);
    void libraryChanged();
    void libraryCleared();

private:
    QList<SongItem*> m_songs;
    QMap<int, SongItem*> m_songMap;  // id -> song for quick lookup
    
    // Pagination
    int m_currentPage;
    int m_totalPages;
    int m_totalCount;
};

#endif // MUSICLIBRARY_H
