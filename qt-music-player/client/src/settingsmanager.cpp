/**
 * SettingsManager Implementation
 * Manages application settings
 */

#include "settingsmanager.h"

SettingsManager* SettingsManager::m_instance = nullptr;

SettingsManager* SettingsManager::instance()
{
    if (!m_instance) {
        m_instance = new SettingsManager();
    }
    return m_instance;
}

SettingsManager::SettingsManager(QObject *parent)
    : QObject(parent)
    , m_settings(new QSettings("QtMusicPlayer", "QtMusicPlayer", this))
{
}

SettingsManager::~SettingsManager()
{
}

// Server settings
QString SettingsManager::serverUrl() const
{
    return m_settings->value("server/url", "http://localhost:5000").toString();
}

void SettingsManager::setServerUrl(const QString& url)
{
    m_settings->setValue("server/url", url);
}

// Authentication
QString SettingsManager::savedUsername() const
{
    return m_settings->value("auth/username", "").toString();
}

void SettingsManager::setSavedUsername(const QString& username)
{
    m_settings->setValue("auth/username", username);
}

QString SettingsManager::savedToken() const
{
    return m_settings->value("auth/token", "").toString();
}

void SettingsManager::setSavedToken(const QString& token)
{
    m_settings->setValue("auth/token", token);
}

QString SettingsManager::savedRefreshToken() const
{
    return m_settings->value("auth/refresh_token", "").toString();
}

void SettingsManager::setSavedRefreshToken(const QString& token)
{
    m_settings->setValue("auth/refresh_token", token);
}

bool SettingsManager::rememberLogin() const
{
    return m_settings->value("auth/remember", false).toBool();
}

void SettingsManager::setRememberLogin(bool remember)
{
    m_settings->setValue("auth/remember", remember);
    if (!remember) {
        clearSavedAuth();
    }
}

void SettingsManager::clearSavedAuth()
{
    m_settings->remove("auth/token");
    m_settings->remove("auth/refresh_token");
}

// Playback settings
int SettingsManager::volume() const
{
    return m_settings->value("playback/volume", 80).toInt();
}

void SettingsManager::setVolume(int volume)
{
    m_settings->setValue("playback/volume", qBound(0, volume, 100));
    emit volumeChanged(volume);
}

PlayMode SettingsManager::playMode() const
{
    QString mode = m_settings->value("playback/mode", "sequential").toString();
    if (mode == "loop_all") return PlayMode::LoopAll;
    if (mode == "loop_one") return PlayMode::LoopOne;
    if (mode == "shuffle") return PlayMode::Shuffle;
    return PlayMode::Sequential;
}

void SettingsManager::setPlayMode(PlayMode mode)
{
    QString modeStr;
    switch (mode) {
        case PlayMode::LoopAll: modeStr = "loop_all"; break;
        case PlayMode::LoopOne: modeStr = "loop_one"; break;
        case PlayMode::Shuffle: modeStr = "shuffle"; break;
        default: modeStr = "sequential"; break;
    }
    m_settings->setValue("playback/mode", modeStr);
    emit playModeChanged(mode);
}

bool SettingsManager::showLyrics() const
{
    return m_settings->value("playback/show_lyrics", true).toBool();
}

void SettingsManager::setShowLyrics(bool show)
{
    m_settings->setValue("playback/show_lyrics", show);
    emit showLyricsChanged(show);
}

int SettingsManager::lyricsOffset() const
{
    return m_settings->value("playback/lyrics_offset", 0).toInt();
}

void SettingsManager::setLyricsOffset(int offset)
{
    m_settings->setValue("playback/lyrics_offset", offset);
    emit lyricsOffsetChanged(offset);
}

// UI settings
QString SettingsManager::theme() const
{
    return m_settings->value("ui/theme", "dark").toString();
}

void SettingsManager::setTheme(const QString& theme)
{
    m_settings->setValue("ui/theme", theme);
    emit themeChanged(theme);
}

bool SettingsManager::minimizeToTray() const
{
    return m_settings->value("ui/minimize_to_tray", true).toBool();
}

void SettingsManager::setMinimizeToTray(bool minimize)
{
    m_settings->setValue("ui/minimize_to_tray", minimize);
}

bool SettingsManager::showNotifications() const
{
    return m_settings->value("ui/show_notifications", true).toBool();
}

void SettingsManager::setShowNotifications(bool show)
{
    m_settings->setValue("ui/show_notifications", show);
}

QByteArray SettingsManager::windowGeometry() const
{
    return m_settings->value("ui/window_geometry").toByteArray();
}

void SettingsManager::setWindowGeometry(const QByteArray& geometry)
{
    m_settings->setValue("ui/window_geometry", geometry);
}

QByteArray SettingsManager::windowState() const
{
    return m_settings->value("ui/window_state").toByteArray();
}

void SettingsManager::setWindowState(const QByteArray& state)
{
    m_settings->setValue("ui/window_state", state);
}

// Last playback state
int SettingsManager::lastSongId() const
{
    return m_settings->value("playback/last_song_id", -1).toInt();
}

void SettingsManager::setLastSongId(int songId)
{
    m_settings->setValue("playback/last_song_id", songId);
}

int SettingsManager::lastPosition() const
{
    return m_settings->value("playback/last_position", 0).toInt();
}

void SettingsManager::setLastPosition(int position)
{
    m_settings->setValue("playback/last_position", position);
}

// Lyrics display settings
int SettingsManager::lyricsFontSize() const
{
    return m_settings->value("lyrics/font_size", 14).toInt();
}

void SettingsManager::setLyricsFontSize(int size)
{
    m_settings->setValue("lyrics/font_size", size);
}

QString SettingsManager::lyricsHighlightColor() const
{
    return m_settings->value("lyrics/highlight_color", "#3498db").toString();
}

void SettingsManager::setLyricsHighlightColor(const QString& color)
{
    m_settings->setValue("lyrics/highlight_color", color);
}

// Music folder
QString SettingsManager::musicFolder() const
{
    return m_settings->value("music/folder", "").toString();
}

void SettingsManager::setMusicFolder(const QString& folder)
{
    m_settings->setValue("music/folder", folder);
}

// Sync with server
void SettingsManager::loadFromServer(const QJsonObject& settings)
{
    if (settings.contains("play_mode")) {
        QString mode = settings["play_mode"].toString();
        if (mode == "loop_all") setPlayMode(PlayMode::LoopAll);
        else if (mode == "loop_one") setPlayMode(PlayMode::LoopOne);
        else if (mode == "shuffle") setPlayMode(PlayMode::Shuffle);
        else setPlayMode(PlayMode::Sequential);
    }
    
    if (settings.contains("volume")) {
        setVolume(settings["volume"].toInt());
    }
    
    if (settings.contains("show_lyrics")) {
        setShowLyrics(settings["show_lyrics"].toBool());
    }
    
    if (settings.contains("lyrics_offset")) {
        setLyricsOffset(settings["lyrics_offset"].toInt());
    }
    
    if (settings.contains("theme")) {
        setTheme(settings["theme"].toString());
    }
    
    if (settings.contains("last_song_id")) {
        setLastSongId(settings["last_song_id"].toInt());
    }
    
    if (settings.contains("last_position")) {
        setLastPosition(settings["last_position"].toInt());
    }
    
    emit settingsChanged();
}

QJsonObject SettingsManager::toServerJson() const
{
    QJsonObject json;
    
    QString modeStr;
    switch (playMode()) {
        case PlayMode::LoopAll: modeStr = "loop_all"; break;
        case PlayMode::LoopOne: modeStr = "loop_one"; break;
        case PlayMode::Shuffle: modeStr = "shuffle"; break;
        default: modeStr = "sequential"; break;
    }
    json["play_mode"] = modeStr;
    json["volume"] = volume();
    json["show_lyrics"] = showLyrics();
    json["lyrics_offset"] = lyricsOffset();
    json["theme"] = theme();
    
    return json;
}

void SettingsManager::resetToDefaults()
{
    m_settings->clear();
    emit settingsChanged();
}
