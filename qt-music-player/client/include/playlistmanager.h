#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>

#include "songitem.h"

/**
 * @brief Playlist - Represents a playlist with songs
 */
class Playlist : public QObject
{
    Q_OBJECT

public:
    explicit Playlist(QObject *parent = nullptr);
    explicit Playlist(const QJsonObject& json, QObject *parent = nullptr);
    ~Playlist();
    
    // Properties
    int id() const { return m_id; }
    void setId(int id) { m_id = id; }
    
    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }
    
    QString description() const { return m_description; }
    void setDescription(const QString& desc) { m_description = desc; }
    
    QString coverUrl() const { return m_coverUrl; }
    void setCoverUrl(const QString& url) { m_coverUrl = url; }
    
    bool isPublic() const { return m_isPublic; }
    void setPublic(bool isPublic) { m_isPublic = isPublic; }
    
    // Songs
    void addSong(SongItem* song);
    void removeSong(int songId);
    void setSongs(const QList<SongItem*>& songs);
    void clearSongs();
    SongItem* songAt(int index) const;
    QList<SongItem*> songs() const { return m_songs; }
    int songCount() const { return m_songs.count(); }
    bool contains(int songId) const;
    int indexOf(int songId) const;
    
    // Reordering
    void moveSong(int fromIndex, int toIndex);
    void shuffleSongs();
    
    // Serialization
    QJsonObject toJson() const;
    static Playlist* fromJson(const QJsonObject& json, QObject* parent = nullptr);

signals:
    void songAdded(SongItem* song);
    void songRemoved(int songId);
    void songsChanged();

private:
    int m_id;
    QString m_name;
    QString m_description;
    QString m_coverUrl;
    bool m_isPublic;
    QList<SongItem*> m_songs;
};

/**
 * @brief PlaylistManager - Manages all user playlists
 */
class PlaylistManager : public QObject
{
    Q_OBJECT

public:
    explicit PlaylistManager(QObject *parent = nullptr);
    ~PlaylistManager();
    
    // Playlist management
    void addPlaylist(Playlist* playlist);
    void removePlaylist(int playlistId);
    void updatePlaylist(int playlistId, const QJsonObject& data);
    void clear();
    
    // Loading from server
    void loadFromJson(const QJsonArray& playlists);
    
    // Retrieval
    Playlist* getPlaylist(int playlistId) const;
    QList<Playlist*> allPlaylists() const;
    int playlistCount() const;
    bool isEmpty() const;
    
    // Current playlist for playback
    Playlist* currentPlaylist() const;
    void setCurrentPlaylist(Playlist* playlist);
    void setCurrentPlaylist(int playlistId);
    
    // Current playing queue (may be different from playlist)
    QList<SongItem*> playQueue() const;
    void setPlayQueue(const QList<SongItem*>& songs);
    void clearPlayQueue();
    SongItem* currentSong() const;
    int currentIndex() const;
    void setCurrentIndex(int index);
    
    // Navigation
    SongItem* nextSong();
    SongItem* previousSong();
    bool hasNext() const;
    bool hasPrevious() const;
    
    // Queue manipulation
    void addToQueue(SongItem* song);
    void removeFromQueue(int index);
    void moveInQueue(int fromIndex, int toIndex);
    void shuffleQueue();

signals:
    void playlistAdded(Playlist* playlist);
    void playlistRemoved(int playlistId);
    void playlistUpdated(int playlistId);
    void playlistsChanged();
    void currentPlaylistChanged(Playlist* playlist);
    void playQueueChanged();
    void currentIndexChanged(int index);

private:
    QList<Playlist*> m_playlists;
    QMap<int, Playlist*> m_playlistMap;
    
    Playlist* m_currentPlaylist;
    QList<SongItem*> m_playQueue;
    int m_currentIndex;
};

#endif // PLAYLISTMANAGER_H
