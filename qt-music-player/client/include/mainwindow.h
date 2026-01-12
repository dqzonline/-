#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QStackedWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QSplitter>
#include <QTreeWidget>
#include <QTimer>
#include <QCloseEvent>

#include "audioplayer.h"
#include "musiclibrary.h"
#include "playlistmanager.h"
#include "lyricswidget.h"
#include "systemtray.h"
#include "networkmanager.h"
#include "settingsmanager.h"

namespace Ui {
class MainWindow;
}

/**
 * @brief MainWindow - Main application window
 * Contains all UI components and coordinates between modules
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    
    // User session
    void setUser(const QJsonObject& user);
    void logout();
    
    // Load initial data
    void loadUserData();

protected:
    void closeEvent(QCloseEvent* event) override;
    void changeEvent(QEvent* event) override;

private slots:
    // Playback control slots
    void onPlayPauseClicked();
    void onStopClicked();
    void onNextClicked();
    void onPreviousClicked();
    void onSeekSliderMoved(int position);
    void onSeekSliderPressed();
    void onSeekSliderReleased();
    void onVolumeSliderChanged(int value);
    void onMuteClicked();
    void onPlayModeClicked();
    
    // Player state slots
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);
    void onPositionChanged(qint64 position);
    void onDurationChanged(qint64 duration);
    void onMediaEnded();
    void onPlayerError(const QString& error);
    
    // Library slots
    void onSongDoubleClicked(QListWidgetItem* item);
    void onSongContextMenu(const QPoint& pos);
    void onSearchTextChanged(const QString& text);
    void onSortChanged(int index);
    void onRefreshLibrary();
    
    // Playlist slots
    void onPlaylistDoubleClicked(QTreeWidgetItem* item, int column);
    void onCreatePlaylist();
    void onDeletePlaylist();
    void onPlaylistContextMenu(const QPoint& pos);
    
    // Song management slots
    void onAddSong();
    void onEditSong();
    void onDeleteSong();
    void onAddLyrics();
    void onEditLyrics();
    
    // Network response slots
    void onSongsReceived(const QJsonArray& songs, int total, int pages, int currentPage);
    void onSongAdded(const QJsonObject& song);
    void onSongUpdated(const QJsonObject& song);
    void onSongDeleted(int songId);
    void onLyricsReceived(const QJsonObject& lyrics);
    void onLyricsNotFound(int songId);
    void onPlaylistsReceived(const QJsonArray& playlists);
    void onPlaylistReceived(const QJsonObject& playlist);
    void onSettingsReceived(const QJsonObject& settings);
    void onPlaybackStateReceived(const QJsonObject& state);
    void onNetworkError(const QString& error);
    
    // Tray slots
    void onTrayActivated(QSystemTrayIcon::ActivationReason reason);
    
    // Timer slots
    void onAutoSaveTimer();
    void onLyricsUpdateTimer();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupPlaybackControls();
    void setupSongList();
    void setupPlaylistPanel();
    void setupLyricsPanel();
    void setupStatusBar();
    void setupSystemTray();
    void setupTimers();
    
    void connectSignals();
    void connectNetworkSignals();
    void connectPlayerSignals();
    void connectTraySignals();
    
    void loadSettings();
    void saveSettings();
    void savePlaybackState();
    void restorePlaybackState();
    
    void playSong(SongItem* song);
    void updateNowPlaying(SongItem* song);
    void updatePlaybackUI();
    void updateSongList();
    void updatePlaylistTree();
    void updatePlayModeButton();
    
    QString formatTime(qint64 ms) const;
    void showStatusMessage(const QString& message, int timeout = 3000);
    void showError(const QString& title, const QString& message);

private:
    Ui::MainWindow *ui;
    
    // Core components
    AudioPlayer* m_player;
    MusicLibrary* m_library;
    PlaylistManager* m_playlistManager;
    SystemTray* m_systemTray;
    
    // Current state
    QJsonObject m_currentUser;
    SongItem* m_currentSong;
    bool m_seekSliderPressed;
    
    // UI Components - Playback
    QPushButton* m_playPauseButton;
    QPushButton* m_stopButton;
    QPushButton* m_nextButton;
    QPushButton* m_previousButton;
    QPushButton* m_playModeButton;
    QPushButton* m_muteButton;
    QSlider* m_seekSlider;
    QSlider* m_volumeSlider;
    QLabel* m_currentTimeLabel;
    QLabel* m_totalTimeLabel;
    QLabel* m_nowPlayingLabel;
    QLabel* m_nowPlayingArtist;
    
    // UI Components - Library
    QLineEdit* m_searchEdit;
    QComboBox* m_sortCombo;
    QListWidget* m_songListWidget;
    QPushButton* m_addSongButton;
    QPushButton* m_refreshButton;
    
    // UI Components - Playlists
    QTreeWidget* m_playlistTree;
    QPushButton* m_createPlaylistButton;
    
    // UI Components - Lyrics
    LyricsWidget* m_lyricsWidget;
    QLabel* m_lyricsOffsetLabel;
    QPushButton* m_lyricsOffsetUpButton;
    QPushButton* m_lyricsOffsetDownButton;
    
    // Layout
    QSplitter* m_mainSplitter;
    QWidget* m_leftPanel;
    QWidget* m_centerPanel;
    QWidget* m_rightPanel;
    
    // Timers
    QTimer* m_autoSaveTimer;
    QTimer* m_lyricsTimer;
};

#endif // MAINWINDOW_H
