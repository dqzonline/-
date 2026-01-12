/**
 * NetworkManager Implementation
 * Handles all HTTP API communications with the server
 */

#include "networkmanager.h"
#include <QNetworkRequest>
#include <QUrlQuery>

NetworkManager* NetworkManager::m_instance = nullptr;

NetworkManager* NetworkManager::instance()
{
    if (!m_instance) {
        m_instance = new NetworkManager();
    }
    return m_instance;
}

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_serverUrl("http://localhost:5000")
{
}

NetworkManager::~NetworkManager()
{
}

void NetworkManager::setServerUrl(const QString& url)
{
    m_serverUrl = url;
    if (m_serverUrl.endsWith('/')) {
        m_serverUrl.chop(1);
    }
}

QString NetworkManager::serverUrl() const
{
    return m_serverUrl;
}

void NetworkManager::setAuthToken(const QString& token)
{
    m_authToken = token;
}

void NetworkManager::setRefreshToken(const QString& token)
{
    m_refreshToken = token;
}

QString NetworkManager::authToken() const
{
    return m_authToken;
}

bool NetworkManager::isLoggedIn() const
{
    return !m_authToken.isEmpty();
}

void NetworkManager::logout()
{
    m_authToken.clear();
    m_refreshToken.clear();
}

QNetworkRequest NetworkManager::createRequest(const QString& endpoint, bool requiresAuth)
{
    QUrl url(m_serverUrl + endpoint);
    QNetworkRequest request(url);
    
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    if (requiresAuth && !m_authToken.isEmpty()) {
        request.setRawHeader("Authorization", ("Bearer " + m_authToken).toUtf8());
    }
    
    return request;
}

void NetworkManager::get(const QString& endpoint, std::function<void(QNetworkReply*)> callback, bool requiresAuth)
{
    QNetworkRequest request = createRequest(endpoint, requiresAuth);
    QNetworkReply* reply = m_networkManager->get(request);
    
    connect(reply, &QNetworkReply::finished, [reply, callback]() {
        callback(reply);
        reply->deleteLater();
    });
}

void NetworkManager::post(const QString& endpoint, const QJsonObject& data,
                          std::function<void(QNetworkReply*)> callback, bool requiresAuth)
{
    QNetworkRequest request = createRequest(endpoint, requiresAuth);
    QByteArray jsonData = QJsonDocument(data).toJson();
    QNetworkReply* reply = m_networkManager->post(request, jsonData);
    
    connect(reply, &QNetworkReply::finished, [reply, callback]() {
        callback(reply);
        reply->deleteLater();
    });
}

void NetworkManager::put(const QString& endpoint, const QJsonObject& data,
                         std::function<void(QNetworkReply*)> callback, bool requiresAuth)
{
    QNetworkRequest request = createRequest(endpoint, requiresAuth);
    QByteArray jsonData = QJsonDocument(data).toJson();
    QNetworkReply* reply = m_networkManager->put(request, jsonData);
    
    connect(reply, &QNetworkReply::finished, [reply, callback]() {
        callback(reply);
        reply->deleteLater();
    });
}

void NetworkManager::del(const QString& endpoint, std::function<void(QNetworkReply*)> callback, bool requiresAuth)
{
    QNetworkRequest request = createRequest(endpoint, requiresAuth);
    QNetworkReply* reply = m_networkManager->deleteResource(request);
    
    connect(reply, &QNetworkReply::finished, [reply, callback]() {
        callback(reply);
        reply->deleteLater();
    });
}

QJsonObject NetworkManager::parseResponse(QNetworkReply* reply)
{
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    return doc.object();
}

bool NetworkManager::checkError(QNetworkReply* reply, QJsonObject& response)
{
    if (reply->error() != QNetworkReply::NoError) {
        QString errorMsg = response.contains("error") 
            ? response["error"].toString() 
            : reply->errorString();
        return true;
    }
    return false;
}

// === Authentication API ===

void NetworkManager::login(const QString& username, const QString& password)
{
    QJsonObject data;
    data["username"] = username;
    data["password"] = password;
    
    post("/api/auth/login", data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            m_authToken = response["access_token"].toString();
            m_refreshToken = response["refresh_token"].toString();
            emit loginSuccess(response["user"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "登录失败";
            emit loginFailed(error);
        }
    }, false);
}

void NetworkManager::registerUser(const QString& username, const QString& password, const QString& email)
{
    QJsonObject data;
    data["username"] = username;
    data["password"] = password;
    if (!email.isEmpty()) {
        data["email"] = email;
    }
    
    post("/api/auth/register", data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            m_authToken = response["access_token"].toString();
            m_refreshToken = response["refresh_token"].toString();
            emit registerSuccess(response["user"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "注册失败";
            emit registerFailed(error);
        }
    }, false);
}

void NetworkManager::refreshToken()
{
    post("/api/auth/refresh", QJsonObject(), [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            m_authToken = response["access_token"].toString();
            emit tokenRefreshed();
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "Token刷新失败";
            emit authError(error);
        }
    }, true);
}

void NetworkManager::getProfile()
{
    get("/api/auth/profile", [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit profileReceived(response["user"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "获取用户信息失败";
            emit authError(error);
        }
    });
}

void NetworkManager::updateProfile(const QJsonObject& data)
{
    put("/api/auth/profile", data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit profileReceived(response["user"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新用户信息失败";
            emit authError(error);
        }
    });
}

void NetworkManager::changePassword(const QString& oldPassword, const QString& newPassword)
{
    QJsonObject data;
    data["old_password"] = oldPassword;
    data["new_password"] = newPassword;
    
    put("/api/auth/password", data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() != QNetworkReply::NoError) {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "修改密码失败";
            emit authError(error);
        }
    });
}

// === Songs API ===

void NetworkManager::getSongs(int page, int perPage, const QString& search,
                              const QString& sortBy, const QString& sortOrder)
{
    QString endpoint = QString("/api/songs?page=%1&per_page=%2&sort_by=%3&sort_order=%4")
        .arg(page).arg(perPage).arg(sortBy).arg(sortOrder);
    
    if (!search.isEmpty()) {
        endpoint += "&search=" + QUrl::toPercentEncoding(search);
    }
    
    get(endpoint, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit songsReceived(
                response["songs"].toArray(),
                response["total"].toInt(),
                response["pages"].toInt(),
                response["current_page"].toInt()
            );
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "获取歌曲列表失败";
            emit songError(error);
        }
    });
}

void NetworkManager::getSong(int songId)
{
    get(QString("/api/songs/%1").arg(songId), [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit songReceived(response["song"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "获取歌曲信息失败";
            emit songError(error);
        }
    });
}

void NetworkManager::addSong(const QJsonObject& songData)
{
    post("/api/songs", songData, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit songAdded(response["song"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "添加歌曲失败";
            emit songError(error);
        }
    });
}

void NetworkManager::updateSong(int songId, const QJsonObject& songData)
{
    put(QString("/api/songs/%1").arg(songId), songData, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit songUpdated(response["song"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新歌曲失败";
            emit songError(error);
        }
    });
}

void NetworkManager::deleteSong(int songId)
{
    del(QString("/api/songs/%1").arg(songId), [this, songId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit songDeleted(songId);
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "删除歌曲失败";
            emit songError(error);
        }
    });
}

void NetworkManager::recordPlay(int songId, int duration)
{
    QJsonObject data;
    data["duration"] = duration;
    
    post(QString("/api/songs/%1/play").arg(songId), data, [this, songId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playRecorded(songId, response["play_count"].toInt());
        }
    });
}

void NetworkManager::getPlayHistory(int page, int perPage)
{
    QString endpoint = QString("/api/songs/history?page=%1&per_page=%2").arg(page).arg(perPage);
    
    get(endpoint, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playHistoryReceived(response["history"].toArray());
        }
    });
}

// === Lyrics API ===

void NetworkManager::getLyrics(int songId)
{
    get(QString("/api/lyrics/song/%1").arg(songId), [this, songId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit lyricsReceived(response["lyrics"].toObject());
        } else {
            int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if (statusCode == 404) {
                emit lyricsNotFound(songId);
            } else {
                QString error = response.contains("error") 
                    ? response["error"].toString() 
                    : "获取歌词失败";
                emit lyricsError(error);
            }
        }
    });
}

void NetworkManager::addLyrics(int songId, const QString& content, int offset, const QString& language)
{
    QJsonObject data;
    data["content"] = content;
    data["offset"] = offset;
    if (!language.isEmpty()) {
        data["language"] = language;
    }
    
    post(QString("/api/lyrics/song/%1").arg(songId), data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit lyricsAdded(response["lyrics"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "添加歌词失败";
            emit lyricsError(error);
        }
    });
}

void NetworkManager::updateLyrics(int songId, const QString& content, int offset)
{
    QJsonObject data;
    data["content"] = content;
    data["offset"] = offset;
    
    put(QString("/api/lyrics/song/%1").arg(songId), data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit lyricsUpdated(response["lyrics"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新歌词失败";
            emit lyricsError(error);
        }
    });
}

void NetworkManager::deleteLyrics(int songId)
{
    del(QString("/api/lyrics/song/%1").arg(songId), [this, songId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit lyricsDeleted(songId);
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "删除歌词失败";
            emit lyricsError(error);
        }
    });
}

void NetworkManager::updateLyricsOffset(int songId, int offset)
{
    QJsonObject data;
    data["offset"] = offset;
    
    put(QString("/api/lyrics/song/%1/offset").arg(songId), data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() != QNetworkReply::NoError) {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新偏移量失败";
            emit lyricsError(error);
        }
    });
}

// === Playlists API ===

void NetworkManager::getPlaylists()
{
    get("/api/playlists", [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistsReceived(response["playlists"].toArray());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "获取播放列表失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::getPlaylist(int playlistId)
{
    get(QString("/api/playlists/%1").arg(playlistId), [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistReceived(response["playlist"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "获取播放列表失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::createPlaylist(const QString& name, const QString& description)
{
    QJsonObject data;
    data["name"] = name;
    if (!description.isEmpty()) {
        data["description"] = description;
    }
    
    post("/api/playlists", data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistCreated(response["playlist"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "创建播放列表失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::updatePlaylist(int playlistId, const QJsonObject& data)
{
    put(QString("/api/playlists/%1").arg(playlistId), data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistUpdated(response["playlist"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新播放列表失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::deletePlaylist(int playlistId)
{
    del(QString("/api/playlists/%1").arg(playlistId), [this, playlistId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistDeleted(playlistId);
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "删除播放列表失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::addSongToPlaylist(int playlistId, int songId)
{
    QJsonObject data;
    data["song_id"] = songId;
    
    post(QString("/api/playlists/%1/songs").arg(playlistId), data, 
         [this, playlistId, songId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistSongAdded(playlistId, songId);
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "添加歌曲失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::removeSongFromPlaylist(int playlistId, int songId)
{
    del(QString("/api/playlists/%1/songs/%2").arg(playlistId).arg(songId),
        [this, playlistId, songId](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistSongRemoved(playlistId, songId);
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "移除歌曲失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::reorderPlaylistSongs(int playlistId, const QList<int>& songIds)
{
    QJsonArray ids;
    for (int id : songIds) {
        ids.append(id);
    }
    
    QJsonObject data;
    data["song_ids"] = ids;
    
    put(QString("/api/playlists/%1/songs/reorder").arg(playlistId), data,
        [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() != QNetworkReply::NoError) {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新顺序失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::exportPlaylist(int playlistId)
{
    get(QString("/api/playlists/export/%1").arg(playlistId), [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistExported(response);
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "导出播放列表失败";
            emit playlistError(error);
        }
    });
}

void NetworkManager::importPlaylist(const QJsonObject& data)
{
    post("/api/playlists/import", data, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playlistImported(response["playlist"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "导入播放列表失败";
            emit playlistError(error);
        }
    });
}

// === Settings API ===

void NetworkManager::getSettings()
{
    get("/api/settings", [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit settingsReceived(response["settings"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "获取设置失败";
            emit settingsError(error);
        }
    });
}

void NetworkManager::updateSettings(const QJsonObject& settings)
{
    put("/api/settings", settings, [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit settingsUpdated(response["settings"].toObject());
        } else {
            QString error = response.contains("error") 
                ? response["error"].toString() 
                : "更新设置失败";
            emit settingsError(error);
        }
    });
}

void NetworkManager::savePlaybackState(int songId, int position, int volume, const QString& playMode)
{
    QJsonObject data;
    data["song_id"] = songId;
    data["position"] = position;
    data["volume"] = volume;
    data["play_mode"] = playMode;
    
    put("/api/settings/playback", data, [this](QNetworkReply* reply) {
        if (reply->error() == QNetworkReply::NoError) {
            emit playbackStateSaved();
        }
    });
}

void NetworkManager::getPlaybackState()
{
    get("/api/settings/playback", [this](QNetworkReply* reply) {
        QJsonObject response = parseResponse(reply);
        
        if (reply->error() == QNetworkReply::NoError) {
            emit playbackStateReceived(response);
        }
    });
}
