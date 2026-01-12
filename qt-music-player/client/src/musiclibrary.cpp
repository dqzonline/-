/**
 * MusicLibrary Implementation
 * Manages the user's music collection
 */

#include "musiclibrary.h"
#include <algorithm>

MusicLibrary::MusicLibrary(QObject *parent)
    : QObject(parent)
    , m_currentPage(1)
    , m_totalPages(1)
    , m_totalCount(0)
{
}

MusicLibrary::~MusicLibrary()
{
    clear();
}

void MusicLibrary::addSong(SongItem* song)
{
    if (!song || m_songMap.contains(song->id())) {
        return;
    }
    
    song->setParent(this);
    m_songs.append(song);
    m_songMap.insert(song->id(), song);
    
    emit songAdded(song);
    emit libraryChanged();
}

void MusicLibrary::addSongs(const QList<SongItem*>& songs)
{
    for (SongItem* song : songs) {
        if (song && !m_songMap.contains(song->id())) {
            song->setParent(this);
            m_songs.append(song);
            m_songMap.insert(song->id(), song);
            emit songAdded(song);
        }
    }
    emit libraryChanged();
}

void MusicLibrary::removeSong(int songId)
{
    SongItem* song = m_songMap.value(songId, nullptr);
    if (!song) return;
    
    m_songs.removeOne(song);
    m_songMap.remove(songId);
    
    emit songRemoved(songId);
    emit libraryChanged();
    
    song->deleteLater();
}

void MusicLibrary::updateSong(int songId, const QJsonObject& data)
{
    SongItem* song = m_songMap.value(songId, nullptr);
    if (!song) return;
    
    if (data.contains("title")) song->setTitle(data["title"].toString());
    if (data.contains("artist")) song->setArtist(data["artist"].toString());
    if (data.contains("album")) song->setAlbum(data["album"].toString());
    if (data.contains("duration")) song->setDuration(data["duration"].toInt());
    if (data.contains("file_path")) song->setFilePath(data["file_path"].toString());
    if (data.contains("cover_url")) song->setCoverUrl(data["cover_url"].toString());
    if (data.contains("has_lyrics")) song->setHasLyrics(data["has_lyrics"].toBool());
    
    emit songUpdated(songId);
    emit libraryChanged();
}

void MusicLibrary::clear()
{
    for (SongItem* song : m_songs) {
        song->deleteLater();
    }
    m_songs.clear();
    m_songMap.clear();
    
    emit libraryCleared();
}

void MusicLibrary::loadFromJson(const QJsonArray& songs)
{
    clear();
    
    for (const QJsonValue& value : songs) {
        SongItem* song = SongItem::fromJson(value.toObject(), this);
        m_songs.append(song);
        m_songMap.insert(song->id(), song);
    }
    
    emit libraryChanged();
}

SongItem* MusicLibrary::getSong(int songId) const
{
    return m_songMap.value(songId, nullptr);
}

SongItem* MusicLibrary::getSongByPath(const QString& filePath) const
{
    for (SongItem* song : m_songs) {
        if (song->filePath() == filePath) {
            return song;
        }
    }
    return nullptr;
}

QList<SongItem*> MusicLibrary::allSongs() const
{
    return m_songs;
}

int MusicLibrary::songCount() const
{
    return m_songs.count();
}

bool MusicLibrary::isEmpty() const
{
    return m_songs.isEmpty();
}

QList<SongItem*> MusicLibrary::search(const QString& query) const
{
    QList<SongItem*> results;
    QString lowerQuery = query.toLower();
    
    for (SongItem* song : m_songs) {
        if (song->title().toLower().contains(lowerQuery) ||
            song->artist().toLower().contains(lowerQuery) ||
            song->album().toLower().contains(lowerQuery)) {
            results.append(song);
        }
    }
    
    return results;
}

QList<SongItem*> MusicLibrary::filterByArtist(const QString& artist) const
{
    QList<SongItem*> results;
    
    for (SongItem* song : m_songs) {
        if (song->artist() == artist) {
            results.append(song);
        }
    }
    
    return results;
}

QList<SongItem*> MusicLibrary::filterByAlbum(const QString& album) const
{
    QList<SongItem*> results;
    
    for (SongItem* song : m_songs) {
        if (song->album() == album) {
            results.append(song);
        }
    }
    
    return results;
}

QList<SongItem*> MusicLibrary::filterByFormat(const QString& format) const
{
    QList<SongItem*> results;
    QString lowerFormat = format.toLower();
    
    for (SongItem* song : m_songs) {
        if (song->format().toLower() == lowerFormat) {
            results.append(song);
        }
    }
    
    return results;
}

void MusicLibrary::sort(SortField field, bool ascending)
{
    std::sort(m_songs.begin(), m_songs.end(),
        [field, ascending](SongItem* a, SongItem* b) {
            bool result = false;
            
            switch (field) {
                case SortByTitle:
                    result = a->title().toLower() < b->title().toLower();
                    break;
                case SortByArtist:
                    result = a->artist().toLower() < b->artist().toLower();
                    break;
                case SortByAlbum:
                    result = a->album().toLower() < b->album().toLower();
                    break;
                case SortByDuration:
                    result = a->duration() < b->duration();
                    break;
                case SortByPlayCount:
                    result = a->playCount() < b->playCount();
                    break;
                case SortByDateAdded:
                    result = a->createdAt() < b->createdAt();
                    break;
                case SortByLastPlayed:
                    result = a->lastPlayed() < b->lastPlayed();
                    break;
            }
            
            return ascending ? result : !result;
        });
    
    emit libraryChanged();
}

QList<SongItem*> MusicLibrary::sorted(SortField field, bool ascending) const
{
    QList<SongItem*> result = m_songs;
    
    std::sort(result.begin(), result.end(),
        [field, ascending](SongItem* a, SongItem* b) {
            bool cmp = false;
            
            switch (field) {
                case SortByTitle:
                    cmp = a->title().toLower() < b->title().toLower();
                    break;
                case SortByArtist:
                    cmp = a->artist().toLower() < b->artist().toLower();
                    break;
                case SortByAlbum:
                    cmp = a->album().toLower() < b->album().toLower();
                    break;
                case SortByDuration:
                    cmp = a->duration() < b->duration();
                    break;
                case SortByPlayCount:
                    cmp = a->playCount() < b->playCount();
                    break;
                case SortByDateAdded:
                    cmp = a->createdAt() < b->createdAt();
                    break;
                case SortByLastPlayed:
                    cmp = a->lastPlayed() < b->lastPlayed();
                    break;
            }
            
            return ascending ? cmp : !cmp;
        });
    
    return result;
}

int MusicLibrary::totalDuration() const
{
    int total = 0;
    for (SongItem* song : m_songs) {
        total += song->duration();
    }
    return total;
}

QString MusicLibrary::totalDurationString() const
{
    int total = totalDuration();
    int hours = total / 3600;
    int mins = (total % 3600) / 60;
    int secs = total % 60;
    
    if (hours > 0) {
        return QString("%1:%2:%3")
            .arg(hours)
            .arg(mins, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }
    return QString("%1:%2").arg(mins).arg(secs, 2, 10, QChar('0'));
}

qint64 MusicLibrary::totalSize() const
{
    qint64 total = 0;
    for (SongItem* song : m_songs) {
        total += song->fileSize();
    }
    return total;
}

QString MusicLibrary::totalSizeString() const
{
    qint64 size = totalSize();
    if (size < 1024 * 1024) {
        return QString("%1 KB").arg(size / 1024.0, 0, 'f', 1);
    } else if (size < 1024 * 1024 * 1024) {
        return QString("%1 MB").arg(size / (1024.0 * 1024.0), 0, 'f', 1);
    } else {
        return QString("%1 GB").arg(size / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
    }
}

QStringList MusicLibrary::artists() const
{
    QSet<QString> artistSet;
    for (SongItem* song : m_songs) {
        if (!song->artist().isEmpty()) {
            artistSet.insert(song->artist());
        }
    }
    QStringList result = artistSet.values();
    result.sort();
    return result;
}

QStringList MusicLibrary::albums() const
{
    QSet<QString> albumSet;
    for (SongItem* song : m_songs) {
        if (!song->album().isEmpty()) {
            albumSet.insert(song->album());
        }
    }
    QStringList result = albumSet.values();
    result.sort();
    return result;
}

QList<SongItem*> MusicLibrary::recentlyPlayed(int limit) const
{
    QList<SongItem*> result = m_songs;
    
    // Filter songs that have been played
    result.erase(
        std::remove_if(result.begin(), result.end(),
            [](SongItem* s) { return !s->lastPlayed().isValid(); }),
        result.end());
    
    // Sort by last played descending
    std::sort(result.begin(), result.end(),
        [](SongItem* a, SongItem* b) {
            return a->lastPlayed() > b->lastPlayed();
        });
    
    // Limit results
    if (result.size() > limit) {
        result = result.mid(0, limit);
    }
    
    return result;
}

QList<SongItem*> MusicLibrary::mostPlayed(int limit) const
{
    QList<SongItem*> result = m_songs;
    
    // Filter songs with play count > 0
    result.erase(
        std::remove_if(result.begin(), result.end(),
            [](SongItem* s) { return s->playCount() == 0; }),
        result.end());
    
    // Sort by play count descending
    std::sort(result.begin(), result.end(),
        [](SongItem* a, SongItem* b) {
            return a->playCount() > b->playCount();
        });
    
    // Limit results
    if (result.size() > limit) {
        result = result.mid(0, limit);
    }
    
    return result;
}

int MusicLibrary::currentPage() const { return m_currentPage; }
int MusicLibrary::totalPages() const { return m_totalPages; }
int MusicLibrary::totalCount() const { return m_totalCount; }

void MusicLibrary::setPageInfo(int current, int total, int count)
{
    m_currentPage = current;
    m_totalPages = total;
    m_totalCount = count;
}
