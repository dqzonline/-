#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QObject>
#include <QSettings>
#include <QString>
#include <QJsonObject>

#include "audioplayer.h"

/**
 * @brief SettingsManager - Manages application settings
 * Singleton pattern for global access
 */
class SettingsManager : public QObject
{
    Q_OBJECT

public:
    static SettingsManager* instance();
    
    // Server settings
    QString serverUrl() const;
    void setServerUrl(const QString& url);
    
    // Authentication (local storage)
    QString savedUsername() const;
    void setSavedUsername(const QString& username);
    QString savedToken() const;
    void setSavedToken(const QString& token);
    QString savedRefreshToken() const;
    void setSavedRefreshToken(const QString& token);
    bool rememberLogin() const;
    void setRememberLogin(bool remember);
    void clearSavedAuth();
    
    // Playback settings
    int volume() const;
    void setVolume(int volume);
    PlayMode playMode() const;
    void setPlayMode(PlayMode mode);
    bool showLyrics() const;
    void setShowLyrics(bool show);
    int lyricsOffset() const;
    void setLyricsOffset(int offset);
    
    // UI settings
    QString theme() const;
    void setTheme(const QString& theme);
    bool minimizeToTray() const;
    void setMinimizeToTray(bool minimize);
    bool showNotifications() const;
    void setShowNotifications(bool show);
    QByteArray windowGeometry() const;
    void setWindowGeometry(const QByteArray& geometry);
    QByteArray windowState() const;
    void setWindowState(const QByteArray& state);
    
    // Last playback state
    int lastSongId() const;
    void setLastSongId(int songId);
    int lastPosition() const;
    void setLastPosition(int position);
    
    // Lyrics display settings
    int lyricsFontSize() const;
    void setLyricsFontSize(int size);
    QString lyricsHighlightColor() const;
    void setLyricsHighlightColor(const QString& color);
    
    // Music folder
    QString musicFolder() const;
    void setMusicFolder(const QString& folder);
    
    // Sync with server
    void loadFromServer(const QJsonObject& settings);
    QJsonObject toServerJson() const;
    
    // Reset
    void resetToDefaults();

signals:
    void volumeChanged(int volume);
    void playModeChanged(PlayMode mode);
    void showLyricsChanged(bool show);
    void lyricsOffsetChanged(int offset);
    void themeChanged(const QString& theme);
    void settingsChanged();

private:
    explicit SettingsManager(QObject *parent = nullptr);
    ~SettingsManager();
    
    // Disable copy
    SettingsManager(const SettingsManager&) = delete;
    SettingsManager& operator=(const SettingsManager&) = delete;
    
    static SettingsManager* m_instance;
    QSettings* m_settings;
};

#endif // SETTINGSMANAGER_H
