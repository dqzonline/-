#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

/**
 * @brief NetworkManager - Handles all HTTP API communications with the server
 * Singleton pattern for global access
 */
class NetworkManager : public QObject
{
    Q_OBJECT

public:
    static NetworkManager* instance();
    
    // Server configuration
    void setServerUrl(const QString& url);
    QString serverUrl() const;
    
    // Authentication
    void setAuthToken(const QString& token);
    void setRefreshToken(const QString& token);
    QString authToken() const;
    bool isLoggedIn() const;
    void logout();
    
    // Auth API
    void login(const QString& username, const QString& password);
    void registerUser(const QString& username, const QString& password, const QString& email = "");
    void refreshToken();
    void getProfile();
    void updateProfile(const QJsonObject& data);
    void changePassword(const QString& oldPassword, const QString& newPassword);
    
    // Songs API
    void getSongs(int page = 1, int perPage = 50, const QString& search = "", 
                  const QString& sortBy = "created_at", const QString& sortOrder = "desc");
    void getSong(int songId);
    void addSong(const QJsonObject& songData);
    void updateSong(int songId, const QJsonObject& songData);
    void deleteSong(int songId);
    void recordPlay(int songId, int duration = 0);
    void getPlayHistory(int page = 1, int perPage = 50);
    
    // Lyrics API
    void getLyrics(int songId);
    void addLyrics(int songId, const QString& content, int offset = 0, const QString& language = "");
    void updateLyrics(int songId, const QString& content, int offset = 0);
    void deleteLyrics(int songId);
    void updateLyricsOffset(int songId, int offset);
    
    // Playlists API
    void getPlaylists();
    void getPlaylist(int playlistId);
    void createPlaylist(const QString& name, const QString& description = "");
    void updatePlaylist(int playlistId, const QJsonObject& data);
    void deletePlaylist(int playlistId);
    void addSongToPlaylist(int playlistId, int songId);
    void removeSongFromPlaylist(int playlistId, int songId);
    void reorderPlaylistSongs(int playlistId, const QList<int>& songIds);
    void exportPlaylist(int playlistId);
    void importPlaylist(const QJsonObject& data);
    
    // Settings API
    void getSettings();
    void updateSettings(const QJsonObject& settings);
    void savePlaybackState(int songId, int position, int volume, const QString& playMode);
    void getPlaybackState();

signals:
    // Auth signals
    void loginSuccess(const QJsonObject& user);
    void loginFailed(const QString& error);
    void registerSuccess(const QJsonObject& user);
    void registerFailed(const QString& error);
    void profileReceived(const QJsonObject& user);
    void tokenRefreshed();
    void authError(const QString& error);
    
    // Songs signals
    void songsReceived(const QJsonArray& songs, int total, int pages, int currentPage);
    void songReceived(const QJsonObject& song);
    void songAdded(const QJsonObject& song);
    void songUpdated(const QJsonObject& song);
    void songDeleted(int songId);
    void playRecorded(int songId, int playCount);
    void playHistoryReceived(const QJsonArray& history);
    void songError(const QString& error);
    
    // Lyrics signals
    void lyricsReceived(const QJsonObject& lyrics);
    void lyricsAdded(const QJsonObject& lyrics);
    void lyricsUpdated(const QJsonObject& lyrics);
    void lyricsDeleted(int songId);
    void lyricsError(const QString& error);
    void lyricsNotFound(int songId);
    
    // Playlists signals
    void playlistsReceived(const QJsonArray& playlists);
    void playlistReceived(const QJsonObject& playlist);
    void playlistCreated(const QJsonObject& playlist);
    void playlistUpdated(const QJsonObject& playlist);
    void playlistDeleted(int playlistId);
    void playlistSongAdded(int playlistId, int songId);
    void playlistSongRemoved(int playlistId, int songId);
    void playlistExported(const QJsonObject& data);
    void playlistImported(const QJsonObject& playlist);
    void playlistError(const QString& error);
    
    // Settings signals
    void settingsReceived(const QJsonObject& settings);
    void settingsUpdated(const QJsonObject& settings);
    void playbackStateReceived(const QJsonObject& state);
    void playbackStateSaved();
    void settingsError(const QString& error);
    
    // General signals
    void networkError(const QString& error);

private:
    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();
    
    // Disable copy
    NetworkManager(const NetworkManager&) = delete;
    NetworkManager& operator=(const NetworkManager&) = delete;
    
    // HTTP request helpers
    QNetworkRequest createRequest(const QString& endpoint, bool requiresAuth = true);
    void get(const QString& endpoint, std::function<void(QNetworkReply*)> callback, bool requiresAuth = true);
    void post(const QString& endpoint, const QJsonObject& data, 
              std::function<void(QNetworkReply*)> callback, bool requiresAuth = true);
    void put(const QString& endpoint, const QJsonObject& data,
             std::function<void(QNetworkReply*)> callback, bool requiresAuth = true);
    void del(const QString& endpoint, std::function<void(QNetworkReply*)> callback, bool requiresAuth = true);
    
    // Response parsing
    QJsonObject parseResponse(QNetworkReply* reply);
    bool checkError(QNetworkReply* reply, QJsonObject& response);
    
    // Member variables
    static NetworkManager* m_instance;
    QNetworkAccessManager* m_networkManager;
    QString m_serverUrl;
    QString m_authToken;
    QString m_refreshToken;
};

#endif // NETWORKMANAGER_H
