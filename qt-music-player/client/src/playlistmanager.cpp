/**
 * PlaylistManager Implementation
 * Manages all user playlists
 */

#include "playlistmanager.h"
#include <algorithm>
#include <random>

// === Playlist Implementation ===

Playlist::Playlist(QObject *parent)
    : QObject(parent)
    , m_id(0)
    , m_isPublic(false)
{
}

Playlist::Playlist(const QJsonObject& json, QObject *parent)
    : QObject(parent)
{
    m_id = json["id"].toInt();
    m_name = json["name"].toString();
    m_description = json["description"].toString();
    m_coverUrl = json["cover_url"].toString();
    m_isPublic = json["is_public"].toBool();
    
    // Load songs if present
    if (json.contains("songs")) {
        QJsonArray songsArray = json["songs"].toArray();
        for (const QJsonValue& value : songsArray) {
            SongItem* song = SongItem::fromJson(value.toObject(), this);
            m_songs.append(song);
        }
    }
}

Playlist::~Playlist()
{
}

void Playlist::addSong(SongItem* song)
{
    if (!song || contains(song->id())) {
        return;
    }
    
    m_songs.append(song);
    emit songAdded(song);
    emit songsChanged();
}

void Playlist::removeSong(int songId)
{
    int index = indexOf(songId);
    if (index < 0) return;
    
    SongItem* song = m_songs.takeAt(index);
    emit songRemoved(songId);
    emit songsChanged();
}

void Playlist::setSongs(const QList<SongItem*>& songs)
{
    m_songs = songs;
    emit songsChanged();
}

void Playlist::clearSongs()
{
    m_songs.clear();
    emit songsChanged();
}

SongItem* Playlist::songAt(int index) const
{
    if (index < 0 || index >= m_songs.count()) {
        return nullptr;
    }
    return m_songs.at(index);
}

bool Playlist::contains(int songId) const
{
    return indexOf(songId) >= 0;
}

int Playlist::indexOf(int songId) const
{
    for (int i = 0; i < m_songs.count(); i++) {
        if (m_songs.at(i)->id() == songId) {
            return i;
        }
    }
    return -1;
}

void Playlist::moveSong(int fromIndex, int toIndex)
{
    if (fromIndex < 0 || fromIndex >= m_songs.count() ||
        toIndex < 0 || toIndex >= m_songs.count()) {
        return;
    }
    
    m_songs.move(fromIndex, toIndex);
    emit songsChanged();
}

void Playlist::shuffleSongs()
{
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(m_songs.begin(), m_songs.end(), g);
    emit songsChanged();
}

QJsonObject Playlist::toJson() const
{
    QJsonObject json;
    json["id"] = m_id;
    json["name"] = m_name;
    json["description"] = m_description;
    json["cover_url"] = m_coverUrl;
    json["is_public"] = m_isPublic;
    
    QJsonArray songsArray;
    for (SongItem* song : m_songs) {
        songsArray.append(song->toJson());
    }
    json["songs"] = songsArray;
    
    return json;
}

Playlist* Playlist::fromJson(const QJsonObject& json, QObject* parent)
{
    return new Playlist(json, parent);
}

// === PlaylistManager Implementation ===

PlaylistManager::PlaylistManager(QObject *parent)
    : QObject(parent)
    , m_currentPlaylist(nullptr)
    , m_currentIndex(-1)
{
}

PlaylistManager::~PlaylistManager()
{
    clear();
}

void PlaylistManager::addPlaylist(Playlist* playlist)
{
    if (!playlist || m_playlistMap.contains(playlist->id())) {
        return;
    }
    
    playlist->setParent(this);
    m_playlists.append(playlist);
    m_playlistMap.insert(playlist->id(), playlist);
    
    emit playlistAdded(playlist);
    emit playlistsChanged();
}

void PlaylistManager::removePlaylist(int playlistId)
{
    Playlist* playlist = m_playlistMap.value(playlistId, nullptr);
    if (!playlist) return;
    
    m_playlists.removeOne(playlist);
    m_playlistMap.remove(playlistId);
    
    if (m_currentPlaylist == playlist) {
        m_currentPlaylist = nullptr;
        emit currentPlaylistChanged(nullptr);
    }
    
    emit playlistRemoved(playlistId);
    emit playlistsChanged();
    
    playlist->deleteLater();
}

void PlaylistManager::updatePlaylist(int playlistId, const QJsonObject& data)
{
    Playlist* playlist = m_playlistMap.value(playlistId, nullptr);
    if (!playlist) return;
    
    if (data.contains("name")) playlist->setName(data["name"].toString());
    if (data.contains("description")) playlist->setDescription(data["description"].toString());
    if (data.contains("cover_url")) playlist->setCoverUrl(data["cover_url"].toString());
    if (data.contains("is_public")) playlist->setPublic(data["is_public"].toBool());
    
    emit playlistUpdated(playlistId);
    emit playlistsChanged();
}

void PlaylistManager::clear()
{
    for (Playlist* playlist : m_playlists) {
        playlist->deleteLater();
    }
    m_playlists.clear();
    m_playlistMap.clear();
    m_currentPlaylist = nullptr;
    m_playQueue.clear();
    m_currentIndex = -1;
    
    emit playlistsChanged();
}

void PlaylistManager::loadFromJson(const QJsonArray& playlists)
{
    clear();
    
    for (const QJsonValue& value : playlists) {
        Playlist* playlist = Playlist::fromJson(value.toObject(), this);
        m_playlists.append(playlist);
        m_playlistMap.insert(playlist->id(), playlist);
    }
    
    emit playlistsChanged();
}

Playlist* PlaylistManager::getPlaylist(int playlistId) const
{
    return m_playlistMap.value(playlistId, nullptr);
}

QList<Playlist*> PlaylistManager::allPlaylists() const
{
    return m_playlists;
}

int PlaylistManager::playlistCount() const
{
    return m_playlists.count();
}

bool PlaylistManager::isEmpty() const
{
    return m_playlists.isEmpty();
}

Playlist* PlaylistManager::currentPlaylist() const
{
    return m_currentPlaylist;
}

void PlaylistManager::setCurrentPlaylist(Playlist* playlist)
{
    if (m_currentPlaylist != playlist) {
        m_currentPlaylist = playlist;
        emit currentPlaylistChanged(playlist);
        
        if (playlist) {
            setPlayQueue(playlist->songs());
        }
    }
}

void PlaylistManager::setCurrentPlaylist(int playlistId)
{
    setCurrentPlaylist(m_playlistMap.value(playlistId, nullptr));
}

QList<SongItem*> PlaylistManager::playQueue() const
{
    return m_playQueue;
}

void PlaylistManager::setPlayQueue(const QList<SongItem*>& songs)
{
    m_playQueue = songs;
    m_currentIndex = songs.isEmpty() ? -1 : 0;
    emit playQueueChanged();
}

void PlaylistManager::clearPlayQueue()
{
    m_playQueue.clear();
    m_currentIndex = -1;
    emit playQueueChanged();
}

SongItem* PlaylistManager::currentSong() const
{
    if (m_currentIndex >= 0 && m_currentIndex < m_playQueue.count()) {
        return m_playQueue.at(m_currentIndex);
    }
    return nullptr;
}

int PlaylistManager::currentIndex() const
{
    return m_currentIndex;
}

void PlaylistManager::setCurrentIndex(int index)
{
    if (index >= -1 && index < m_playQueue.count() && index != m_currentIndex) {
        m_currentIndex = index;
        emit currentIndexChanged(index);
    }
}

SongItem* PlaylistManager::nextSong()
{
    if (m_playQueue.isEmpty()) {
        return nullptr;
    }
    
    m_currentIndex++;
    if (m_currentIndex >= m_playQueue.count()) {
        m_currentIndex = 0;  // Loop back to beginning
    }
    
    emit currentIndexChanged(m_currentIndex);
    return currentSong();
}

SongItem* PlaylistManager::previousSong()
{
    if (m_playQueue.isEmpty()) {
        return nullptr;
    }
    
    m_currentIndex--;
    if (m_currentIndex < 0) {
        m_currentIndex = m_playQueue.count() - 1;  // Loop to end
    }
    
    emit currentIndexChanged(m_currentIndex);
    return currentSong();
}

bool PlaylistManager::hasNext() const
{
    return !m_playQueue.isEmpty() && m_currentIndex < m_playQueue.count() - 1;
}

bool PlaylistManager::hasPrevious() const
{
    return !m_playQueue.isEmpty() && m_currentIndex > 0;
}

void PlaylistManager::addToQueue(SongItem* song)
{
    if (song) {
        m_playQueue.append(song);
        if (m_currentIndex < 0) {
            m_currentIndex = 0;
        }
        emit playQueueChanged();
    }
}

void PlaylistManager::removeFromQueue(int index)
{
    if (index >= 0 && index < m_playQueue.count()) {
        m_playQueue.removeAt(index);
        
        if (index < m_currentIndex) {
            m_currentIndex--;
        } else if (index == m_currentIndex) {
            if (m_currentIndex >= m_playQueue.count()) {
                m_currentIndex = m_playQueue.count() - 1;
            }
            emit currentIndexChanged(m_currentIndex);
        }
        
        emit playQueueChanged();
    }
}

void PlaylistManager::moveInQueue(int fromIndex, int toIndex)
{
    if (fromIndex >= 0 && fromIndex < m_playQueue.count() &&
        toIndex >= 0 && toIndex < m_playQueue.count()) {
        
        SongItem* song = m_playQueue.takeAt(fromIndex);
        m_playQueue.insert(toIndex, song);
        
        // Update current index
        if (m_currentIndex == fromIndex) {
            m_currentIndex = toIndex;
        } else if (fromIndex < m_currentIndex && toIndex >= m_currentIndex) {
            m_currentIndex--;
        } else if (fromIndex > m_currentIndex && toIndex <= m_currentIndex) {
            m_currentIndex++;
        }
        
        emit playQueueChanged();
    }
}

void PlaylistManager::shuffleQueue()
{
    if (m_playQueue.count() <= 1) return;
    
    SongItem* current = currentSong();
    
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(m_playQueue.begin(), m_playQueue.end(), g);
    
    // Keep current song at current position or find its new position
    if (current) {
        m_currentIndex = m_playQueue.indexOf(current);
    }
    
    emit playQueueChanged();
}
