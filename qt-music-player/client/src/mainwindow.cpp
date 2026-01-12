/**
 * MainWindow Implementation
 * Main application window
 */

#include "mainwindow.h"
#include "addsongdialog.h"
#include "addlyricsdialog.h"
#include "playlistdialog.h"

#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QApplication>
#include <QScreen>
#include <QStyle>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(nullptr)
    , m_player(new AudioPlayer(this))
    , m_library(new MusicLibrary(this))
    , m_playlistManager(new PlaylistManager(this))
    , m_systemTray(new SystemTray(this))
    , m_currentSong(nullptr)
    , m_seekSliderPressed(false)
    , m_autoSaveTimer(new QTimer(this))
    , m_lyricsTimer(new QTimer(this))
{
    setupUI();
    connectSignals();
    loadSettings();
    
    // Setup system tray
    m_systemTray->show();
    
    // Setup auto-save timer (every 30 seconds)
    m_autoSaveTimer->setInterval(30000);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &MainWindow::onAutoSaveTimer);
    m_autoSaveTimer->start();
    
    // Setup lyrics update timer
    m_lyricsTimer->setInterval(50);  // 50ms for smooth lyrics
    connect(m_lyricsTimer, &QTimer::timeout, this, &MainWindow::onLyricsUpdateTimer);
}

MainWindow::~MainWindow()
{
    saveSettings();
    savePlaybackState();
}

void MainWindow::setupUI()
{
    setWindowTitle("Qt Music Player");
    setMinimumSize(1000, 700);
    
    // Center on screen
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int x = (screenGeometry.width() - 1200) / 2;
    int y = (screenGeometry.height() - 800) / 2;
    setGeometry(x, y, 1200, 800);
    
    // Create central widget
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Main layout with splitter
    m_mainSplitter = new QSplitter(Qt::Horizontal, this);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Setup panels
    setupPlaylistPanel();
    setupSongList();
    setupLyricsPanel();
    
    m_mainSplitter->addWidget(m_leftPanel);
    m_mainSplitter->addWidget(m_centerPanel);
    m_mainSplitter->addWidget(m_rightPanel);
    m_mainSplitter->setSizes({200, 500, 300});
    
    mainLayout->addWidget(m_mainSplitter, 1);
    
    // Setup playback controls at bottom
    setupPlaybackControls();
    QWidget* controlsWidget = new QWidget(this);
    controlsWidget->setObjectName("controlsWidget");
    controlsWidget->setStyleSheet(
        "#controlsWidget {"
        "  background-color: #1a1a1a;"
        "  border-top: 1px solid #333;"
        "}"
    );
    controlsWidget->setFixedHeight(100);
    
    QVBoxLayout* controlsLayout = new QVBoxLayout(controlsWidget);
    controlsLayout->setContentsMargins(15, 10, 15, 10);
    
    // Now playing info
    QHBoxLayout* nowPlayingLayout = new QHBoxLayout();
    m_nowPlayingLabel = new QLabel("未在播放", this);
    m_nowPlayingLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    m_nowPlayingArtist = new QLabel("", this);
    m_nowPlayingArtist->setStyleSheet("font-size: 12px; color: gray;");
    nowPlayingLayout->addWidget(m_nowPlayingLabel);
    nowPlayingLayout->addWidget(m_nowPlayingArtist);
    nowPlayingLayout->addStretch();
    controlsLayout->addLayout(nowPlayingLayout);
    
    // Seek slider
    QHBoxLayout* seekLayout = new QHBoxLayout();
    m_currentTimeLabel = new QLabel("0:00", this);
    m_currentTimeLabel->setFixedWidth(50);
    m_seekSlider = new QSlider(Qt::Horizontal, this);
    m_seekSlider->setRange(0, 1000);
    m_totalTimeLabel = new QLabel("0:00", this);
    m_totalTimeLabel->setFixedWidth(50);
    seekLayout->addWidget(m_currentTimeLabel);
    seekLayout->addWidget(m_seekSlider);
    seekLayout->addWidget(m_totalTimeLabel);
    controlsLayout->addLayout(seekLayout);
    
    // Control buttons
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    
    m_previousButton = new QPushButton(this);
    m_previousButton->setIcon(style()->standardIcon(QStyle::SP_MediaSkipBackward));
    m_previousButton->setFixedSize(40, 40);
    m_previousButton->setToolTip("上一曲");
    
    m_playPauseButton = new QPushButton(this);
    m_playPauseButton->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    m_playPauseButton->setFixedSize(50, 50);
    m_playPauseButton->setToolTip("播放/暂停");
    
    m_nextButton = new QPushButton(this);
    m_nextButton->setIcon(style()->standardIcon(QStyle::SP_MediaSkipForward));
    m_nextButton->setFixedSize(40, 40);
    m_nextButton->setToolTip("下一曲");
    
    m_stopButton = new QPushButton(this);
    m_stopButton->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    m_stopButton->setFixedSize(35, 35);
    m_stopButton->setToolTip("停止");
    
    m_playModeButton = new QPushButton("顺序", this);
    m_playModeButton->setFixedWidth(60);
    m_playModeButton->setToolTip("切换播放模式");
    
    m_muteButton = new QPushButton(this);
    m_muteButton->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
    m_muteButton->setFixedSize(35, 35);
    m_muteButton->setToolTip("静音");
    
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(80);
    m_volumeSlider->setFixedWidth(100);
    m_volumeSlider->setToolTip("音量");
    
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(m_previousButton);
    buttonsLayout->addWidget(m_playPauseButton);
    buttonsLayout->addWidget(m_nextButton);
    buttonsLayout->addWidget(m_stopButton);
    buttonsLayout->addSpacing(30);
    buttonsLayout->addWidget(m_playModeButton);
    buttonsLayout->addSpacing(30);
    buttonsLayout->addWidget(m_muteButton);
    buttonsLayout->addWidget(m_volumeSlider);
    buttonsLayout->addStretch();
    
    controlsLayout->addLayout(buttonsLayout);
    
    mainLayout->addWidget(controlsWidget);
    
    // Setup menu bar and status bar
    setupMenuBar();
    setupStatusBar();
}

void MainWindow::setupPlaylistPanel()
{
    m_leftPanel = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(m_leftPanel);
    layout->setContentsMargins(10, 10, 5, 10);
    
    QLabel* title = new QLabel("播放列表", this);
    title->setStyleSheet("font-size: 14px; font-weight: bold;");
    layout->addWidget(title);
    
    m_playlistTree = new QTreeWidget(this);
    m_playlistTree->setHeaderHidden(true);
    m_playlistTree->setContextMenuPolicy(Qt::CustomContextMenu);
    layout->addWidget(m_playlistTree);
    
    m_createPlaylistButton = new QPushButton("+ 新建播放列表", this);
    layout->addWidget(m_createPlaylistButton);
}

void MainWindow::setupSongList()
{
    m_centerPanel = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(m_centerPanel);
    layout->setContentsMargins(5, 10, 5, 10);
    
    // Toolbar
    QHBoxLayout* toolbarLayout = new QHBoxLayout();
    
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索歌曲...");
    m_searchEdit->setClearButtonEnabled(true);
    
    m_sortCombo = new QComboBox(this);
    m_sortCombo->addItem("添加时间", "created_at");
    m_sortCombo->addItem("标题", "title");
    m_sortCombo->addItem("艺术家", "artist");
    m_sortCombo->addItem("专辑", "album");
    m_sortCombo->addItem("播放次数", "play_count");
    
    m_addSongButton = new QPushButton("添加歌曲", this);
    m_addSongButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogNewFolder));
    
    m_refreshButton = new QPushButton(this);
    m_refreshButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    m_refreshButton->setToolTip("刷新");
    m_refreshButton->setFixedSize(30, 30);
    
    toolbarLayout->addWidget(m_searchEdit);
    toolbarLayout->addWidget(m_sortCombo);
    toolbarLayout->addWidget(m_addSongButton);
    toolbarLayout->addWidget(m_refreshButton);
    
    layout->addLayout(toolbarLayout);
    
    // Song list
    m_songListWidget = new QListWidget(this);
    m_songListWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    m_songListWidget->setAlternatingRowColors(true);
    m_songListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(m_songListWidget);
}

void MainWindow::setupLyricsPanel()
{
    m_rightPanel = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(m_rightPanel);
    layout->setContentsMargins(5, 10, 10, 10);
    
    // Header
    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* title = new QLabel("歌词", this);
    title->setStyleSheet("font-size: 14px; font-weight: bold;");
    
    m_lyricsOffsetLabel = new QLabel("偏移: 0ms", this);
    m_lyricsOffsetLabel->setStyleSheet("font-size: 11px; color: gray;");
    
    m_lyricsOffsetUpButton = new QPushButton("+", this);
    m_lyricsOffsetUpButton->setFixedSize(25, 25);
    m_lyricsOffsetUpButton->setToolTip("歌词提前 100ms");
    
    m_lyricsOffsetDownButton = new QPushButton("-", this);
    m_lyricsOffsetDownButton->setFixedSize(25, 25);
    m_lyricsOffsetDownButton->setToolTip("歌词延后 100ms");
    
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(m_lyricsOffsetLabel);
    headerLayout->addWidget(m_lyricsOffsetDownButton);
    headerLayout->addWidget(m_lyricsOffsetUpButton);
    
    layout->addLayout(headerLayout);
    
    // Lyrics widget
    m_lyricsWidget = new LyricsWidget(this);
    layout->addWidget(m_lyricsWidget);
}

void MainWindow::setupPlaybackControls()
{
    // Controls are set up in setupUI
}

void MainWindow::setupMenuBar()
{
    QMenuBar* menuBar = this->menuBar();
    
    // File menu
    QMenu* fileMenu = menuBar->addMenu("文件(&F)");
    fileMenu->addAction("添加歌曲(&A)...", this, &MainWindow::onAddSong, QKeySequence("Ctrl+O"));
    fileMenu->addAction("添加歌词(&L)...", this, &MainWindow::onAddLyrics);
    fileMenu->addSeparator();
    fileMenu->addAction("刷新库(&R)", this, &MainWindow::onRefreshLibrary, QKeySequence("F5"));
    fileMenu->addSeparator();
    fileMenu->addAction("退出(&Q)", qApp, &QApplication::quit, QKeySequence("Ctrl+Q"));
    
    // Playback menu
    QMenu* playbackMenu = menuBar->addMenu("播放(&P)");
    playbackMenu->addAction("播放/暂停", this, &MainWindow::onPlayPauseClicked, QKeySequence("Space"));
    playbackMenu->addAction("停止", this, &MainWindow::onStopClicked);
    playbackMenu->addAction("上一曲", this, &MainWindow::onPreviousClicked, QKeySequence("Ctrl+Left"));
    playbackMenu->addAction("下一曲", this, &MainWindow::onNextClicked, QKeySequence("Ctrl+Right"));
    playbackMenu->addSeparator();
    playbackMenu->addAction("切换播放模式", this, &MainWindow::onPlayModeClicked, QKeySequence("M"));
    
    // Playlist menu
    QMenu* playlistMenu = menuBar->addMenu("播放列表(&L)");
    playlistMenu->addAction("新建播放列表...", this, &MainWindow::onCreatePlaylist, QKeySequence("Ctrl+N"));
    
    // Help menu
    QMenu* helpMenu = menuBar->addMenu("帮助(&H)");
    helpMenu->addAction("关于(&A)", [this]() {
        QMessageBox::about(this, "关于 Qt Music Player",
            "Qt Music Player v1.0.0\n\n"
            "一个基于Qt 5的跨平台音乐播放器\n\n"
            "功能特点:\n"
            "- 支持多种音频格式\n"
            "- LRC歌词同步显示\n"
            "- 播放列表管理\n"
            "- 多种播放模式\n"
            "- 系统托盘支持");
    });
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage("就绪");
}

void MainWindow::setupSystemTray()
{
    // Already done in constructor
}

void MainWindow::setupTimers()
{
    // Already done in constructor
}

void MainWindow::connectSignals()
{
    // Playback controls
    connect(m_playPauseButton, &QPushButton::clicked, this, &MainWindow::onPlayPauseClicked);
    connect(m_stopButton, &QPushButton::clicked, this, &MainWindow::onStopClicked);
    connect(m_nextButton, &QPushButton::clicked, this, &MainWindow::onNextClicked);
    connect(m_previousButton, &QPushButton::clicked, this, &MainWindow::onPreviousClicked);
    connect(m_playModeButton, &QPushButton::clicked, this, &MainWindow::onPlayModeClicked);
    connect(m_muteButton, &QPushButton::clicked, this, &MainWindow::onMuteClicked);
    
    // Sliders
    connect(m_seekSlider, &QSlider::sliderMoved, this, &MainWindow::onSeekSliderMoved);
    connect(m_seekSlider, &QSlider::sliderPressed, this, &MainWindow::onSeekSliderPressed);
    connect(m_seekSlider, &QSlider::sliderReleased, this, &MainWindow::onSeekSliderReleased);
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::onVolumeSliderChanged);
    
    // Song list
    connect(m_songListWidget, &QListWidget::itemDoubleClicked, this, &MainWindow::onSongDoubleClicked);
    connect(m_songListWidget, &QListWidget::customContextMenuRequested, this, &MainWindow::onSongContextMenu);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    connect(m_sortCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSortChanged);
    connect(m_addSongButton, &QPushButton::clicked, this, &MainWindow::onAddSong);
    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshLibrary);
    
    // Playlist
    connect(m_playlistTree, &QTreeWidget::itemDoubleClicked, this, &MainWindow::onPlaylistDoubleClicked);
    connect(m_playlistTree, &QTreeWidget::customContextMenuRequested, this, &MainWindow::onPlaylistContextMenu);
    connect(m_createPlaylistButton, &QPushButton::clicked, this, &MainWindow::onCreatePlaylist);
    
    // Lyrics offset
    connect(m_lyricsOffsetUpButton, &QPushButton::clicked, [this]() {
        m_lyricsWidget->adjustOffset(100);
        m_lyricsOffsetLabel->setText(QString("偏移: %1ms").arg(m_lyricsWidget->offset()));
    });
    connect(m_lyricsOffsetDownButton, &QPushButton::clicked, [this]() {
        m_lyricsWidget->adjustOffset(-100);
        m_lyricsOffsetLabel->setText(QString("偏移: %1ms").arg(m_lyricsWidget->offset()));
    });
    
    // Connect player signals
    connectPlayerSignals();
    
    // Connect network signals
    connectNetworkSignals();
    
    // Connect tray signals
    connectTraySignals();
}

void MainWindow::connectPlayerSignals()
{
    connect(m_player, &AudioPlayer::playbackStateChanged, this, &MainWindow::onPlaybackStateChanged);
    connect(m_player, &AudioPlayer::positionChanged, this, &MainWindow::onPositionChanged);
    connect(m_player, &AudioPlayer::durationChanged, this, &MainWindow::onDurationChanged);
    connect(m_player, &AudioPlayer::mediaEnded, this, &MainWindow::onMediaEnded);
    connect(m_player, &AudioPlayer::error, this, &MainWindow::onPlayerError);
}

void MainWindow::connectNetworkSignals()
{
    NetworkManager* net = NetworkManager::instance();
    
    connect(net, &NetworkManager::songsReceived, this, &MainWindow::onSongsReceived);
    connect(net, &NetworkManager::songAdded, this, &MainWindow::onSongAdded);
    connect(net, &NetworkManager::songUpdated, this, &MainWindow::onSongUpdated);
    connect(net, &NetworkManager::songDeleted, this, &MainWindow::onSongDeleted);
    connect(net, &NetworkManager::lyricsReceived, this, &MainWindow::onLyricsReceived);
    connect(net, &NetworkManager::lyricsNotFound, this, &MainWindow::onLyricsNotFound);
    connect(net, &NetworkManager::playlistsReceived, this, &MainWindow::onPlaylistsReceived);
    connect(net, &NetworkManager::playlistReceived, this, &MainWindow::onPlaylistReceived);
    connect(net, &NetworkManager::settingsReceived, this, &MainWindow::onSettingsReceived);
    connect(net, &NetworkManager::playbackStateReceived, this, &MainWindow::onPlaybackStateReceived);
    connect(net, &NetworkManager::networkError, this, &MainWindow::onNetworkError);
}

void MainWindow::connectTraySignals()
{
    connect(m_systemTray, &SystemTray::playPauseClicked, this, &MainWindow::onPlayPauseClicked);
    connect(m_systemTray, &SystemTray::stopClicked, this, &MainWindow::onStopClicked);
    connect(m_systemTray, &SystemTray::nextClicked, this, &MainWindow::onNextClicked);
    connect(m_systemTray, &SystemTray::previousClicked, this, &MainWindow::onPreviousClicked);
    connect(m_systemTray, &SystemTray::showWindowClicked, [this]() {
        showNormal();
        activateWindow();
        raise();
    });
    connect(m_systemTray, &SystemTray::quitClicked, qApp, &QApplication::quit);
    connect(m_systemTray, &SystemTray::activated, this, &MainWindow::onTrayActivated);
}

void MainWindow::setUser(const QJsonObject& user)
{
    m_currentUser = user;
    setWindowTitle(QString("Qt Music Player - %1").arg(user["username"].toString()));
}

void MainWindow::loadUserData()
{
    NetworkManager* net = NetworkManager::instance();
    net->getSongs();
    net->getPlaylists();
    net->getSettings();
    net->getPlaybackState();
}

void MainWindow::logout()
{
    NetworkManager::instance()->logout();
    SettingsManager::instance()->clearSavedAuth();
    m_library->clear();
    m_playlistManager->clear();
    m_currentUser = QJsonObject();
}

// === Playback Control Slots ===

void MainWindow::onPlayPauseClicked()
{
    if (m_player->isPlaying()) {
        m_player->pause();
    } else if (m_currentSong) {
        m_player->play();
    } else {
        // Try to play first song
        if (!m_library->isEmpty()) {
            playSong(m_library->allSongs().first());
        }
    }
}

void MainWindow::onStopClicked()
{
    m_player->stop();
    m_lyricsTimer->stop();
}

void MainWindow::onNextClicked()
{
    SongItem* next = m_playlistManager->nextSong();
    if (next) {
        playSong(next);
    } else if (!m_library->isEmpty()) {
        // Play first song
        playSong(m_library->allSongs().first());
    }
}

void MainWindow::onPreviousClicked()
{
    // If position > 3 seconds, restart current song
    if (m_player->position() > 3000) {
        m_player->setPosition(0);
        return;
    }
    
    SongItem* prev = m_playlistManager->previousSong();
    if (prev) {
        playSong(prev);
    }
}

void MainWindow::onSeekSliderMoved(int position)
{
    if (m_player->duration() > 0) {
        qint64 newPos = (position * m_player->duration()) / 1000;
        m_currentTimeLabel->setText(formatTime(newPos));
    }
}

void MainWindow::onSeekSliderPressed()
{
    m_seekSliderPressed = true;
}

void MainWindow::onSeekSliderReleased()
{
    m_seekSliderPressed = false;
    if (m_player->duration() > 0) {
        qint64 newPos = (m_seekSlider->value() * m_player->duration()) / 1000;
        m_player->setPosition(newPos);
    }
}

void MainWindow::onVolumeSliderChanged(int value)
{
    m_player->setVolume(value);
    SettingsManager::instance()->setVolume(value);
}

void MainWindow::onMuteClicked()
{
    m_player->toggleMute();
    if (m_player->isMuted()) {
        m_muteButton->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
    } else {
        m_muteButton->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
    }
}

void MainWindow::onPlayModeClicked()
{
    PlayMode mode = m_player->playMode();
    switch (mode) {
        case PlayMode::Sequential:
            m_player->setPlayMode(PlayMode::LoopAll);
            break;
        case PlayMode::LoopAll:
            m_player->setPlayMode(PlayMode::LoopOne);
            break;
        case PlayMode::LoopOne:
            m_player->setPlayMode(PlayMode::Shuffle);
            break;
        case PlayMode::Shuffle:
            m_player->setPlayMode(PlayMode::Sequential);
            break;
    }
    updatePlayModeButton();
    SettingsManager::instance()->setPlayMode(m_player->playMode());
}

// === Player State Slots ===

void MainWindow::onPlaybackStateChanged(QMediaPlayer::PlaybackState state)
{
    updatePlaybackUI();
    
    if (state == QMediaPlayer::PlayingState) {
        m_lyricsTimer->start();
        m_systemTray->setPlayingState(true);
    } else {
        m_lyricsTimer->stop();
        m_systemTray->setPlayingState(false);
    }
}

void MainWindow::onPositionChanged(qint64 position)
{
    if (!m_seekSliderPressed && m_player->duration() > 0) {
        int sliderPos = (position * 1000) / m_player->duration();
        m_seekSlider->setValue(sliderPos);
        m_currentTimeLabel->setText(formatTime(position));
    }
}

void MainWindow::onDurationChanged(qint64 duration)
{
    m_totalTimeLabel->setText(formatTime(duration));
    m_lyricsWidget->setDuration(duration);
}

void MainWindow::onMediaEnded()
{
    PlayMode mode = m_player->playMode();
    
    if (mode == PlayMode::LoopOne) {
        m_player->setPosition(0);
        m_player->play();
    } else if (mode == PlayMode::Shuffle) {
        // Play random song
        QList<SongItem*> songs = m_library->allSongs();
        if (!songs.isEmpty()) {
            int index = rand() % songs.count();
            playSong(songs[index]);
        }
    } else {
        onNextClicked();
    }
}

void MainWindow::onPlayerError(const QString& error)
{
    showError("播放错误", error);
}

// === Library Slots ===

void MainWindow::onSongDoubleClicked(QListWidgetItem* item)
{
    int songId = item->data(Qt::UserRole).toInt();
    SongItem* song = m_library->getSong(songId);
    if (song) {
        playSong(song);
    }
}

void MainWindow::onSongContextMenu(const QPoint& pos)
{
    QListWidgetItem* item = m_songListWidget->itemAt(pos);
    if (!item) return;
    
    QMenu menu(this);
    menu.addAction("播放", [this, item]() {
        onSongDoubleClicked(item);
    });
    menu.addSeparator();
    menu.addAction("编辑", this, &MainWindow::onEditSong);
    menu.addAction("添加/编辑歌词", this, &MainWindow::onAddLyrics);
    menu.addSeparator();
    menu.addAction("删除", this, &MainWindow::onDeleteSong);
    
    menu.exec(m_songListWidget->mapToGlobal(pos));
}

void MainWindow::onSearchTextChanged(const QString& text)
{
    updateSongList();
}

void MainWindow::onSortChanged(int index)
{
    Q_UNUSED(index);
    updateSongList();
}

void MainWindow::onRefreshLibrary()
{
    NetworkManager::instance()->getSongs();
    showStatusMessage("正在刷新...");
}

// === Playlist Slots ===

void MainWindow::onPlaylistDoubleClicked(QTreeWidgetItem* item, int column)
{
    Q_UNUSED(column);
    int playlistId = item->data(0, Qt::UserRole).toInt();
    NetworkManager::instance()->getPlaylist(playlistId);
}

void MainWindow::onCreatePlaylist()
{
    PlaylistDialog dialog(this);
    
    connect(&dialog, &PlaylistDialog::playlistReady,
        [](const QString& name, const QString& desc, bool isPublic) {
            NetworkManager::instance()->createPlaylist(name, desc);
            Q_UNUSED(isPublic);
        });
    
    dialog.exec();
}

void MainWindow::onDeletePlaylist()
{
    QTreeWidgetItem* item = m_playlistTree->currentItem();
    if (!item) return;
    
    int playlistId = item->data(0, Qt::UserRole).toInt();
    QString name = item->text(0);
    
    if (QMessageBox::question(this, "删除播放列表",
            QString("确定要删除播放列表 \"%1\" 吗？").arg(name)) == QMessageBox::Yes) {
        NetworkManager::instance()->deletePlaylist(playlistId);
    }
}

void MainWindow::onPlaylistContextMenu(const QPoint& pos)
{
    QTreeWidgetItem* item = m_playlistTree->itemAt(pos);
    if (!item) return;
    
    QMenu menu(this);
    menu.addAction("播放", [this, item]() {
        onPlaylistDoubleClicked(item, 0);
    });
    menu.addSeparator();
    menu.addAction("删除", this, &MainWindow::onDeletePlaylist);
    
    menu.exec(m_playlistTree->mapToGlobal(pos));
}

// === Song Management Slots ===

void MainWindow::onAddSong()
{
    AddSongDialog dialog(this);
    
    connect(&dialog, &AddSongDialog::songDataReady,
        [](const QString& title, const QString& artist, const QString& album,
           const QString& filePath, int duration) {
            QJsonObject data;
            data["title"] = title;
            data["artist"] = artist;
            data["album"] = album;
            data["file_path"] = filePath;
            data["duration"] = duration;
            NetworkManager::instance()->addSong(data);
        });
    
    dialog.exec();
}

void MainWindow::onEditSong()
{
    QListWidgetItem* item = m_songListWidget->currentItem();
    if (!item) return;
    
    int songId = item->data(Qt::UserRole).toInt();
    SongItem* song = m_library->getSong(songId);
    if (!song) return;
    
    AddSongDialog dialog(this);
    dialog.setEditMode(true);
    dialog.setTitle(song->title());
    dialog.setArtist(song->artist());
    dialog.setAlbum(song->album());
    dialog.setFilePath(song->filePath());
    dialog.setDuration(song->duration());
    
    connect(&dialog, &AddSongDialog::songDataReady,
        [songId](const QString& title, const QString& artist, const QString& album,
                 const QString& filePath, int duration) {
            QJsonObject data;
            data["title"] = title;
            data["artist"] = artist;
            data["album"] = album;
            data["file_path"] = filePath;
            data["duration"] = duration;
            NetworkManager::instance()->updateSong(songId, data);
        });
    
    dialog.exec();
}

void MainWindow::onDeleteSong()
{
    QListWidgetItem* item = m_songListWidget->currentItem();
    if (!item) return;
    
    int songId = item->data(Qt::UserRole).toInt();
    SongItem* song = m_library->getSong(songId);
    if (!song) return;
    
    if (QMessageBox::question(this, "删除歌曲",
            QString("确定要删除歌曲 \"%1\" 吗？").arg(song->title())) == QMessageBox::Yes) {
        NetworkManager::instance()->deleteSong(songId);
    }
}

void MainWindow::onAddLyrics()
{
    QListWidgetItem* item = m_songListWidget->currentItem();
    if (!item && !m_currentSong) {
        showError("提示", "请先选择一首歌曲");
        return;
    }
    
    int songId = item ? item->data(Qt::UserRole).toInt() : m_currentSong->id();
    SongItem* song = m_library->getSong(songId);
    if (!song) return;
    
    AddLyricsDialog dialog(this);
    dialog.setSongInfo(song->title(), song->artist());
    dialog.setEditMode(song->hasLyrics());
    
    connect(&dialog, &AddLyricsDialog::lyricsReady,
        [songId](const QString& content, int offset, const QString& language) {
            NetworkManager::instance()->addLyrics(songId, content, offset, language);
        });
    
    dialog.exec();
}

void MainWindow::onEditLyrics()
{
    onAddLyrics();  // Same dialog, different mode
}

// === Network Response Slots ===

void MainWindow::onSongsReceived(const QJsonArray& songs, int total, int pages, int currentPage)
{
    m_library->loadFromJson(songs);
    m_library->setPageInfo(currentPage, pages, total);
    updateSongList();
    showStatusMessage(QString("已加载 %1 首歌曲").arg(songs.count()));
}

void MainWindow::onSongAdded(const QJsonObject& song)
{
    SongItem* newSong = SongItem::fromJson(song, m_library);
    m_library->addSong(newSong);
    updateSongList();
    showStatusMessage("歌曲添加成功");
}

void MainWindow::onSongUpdated(const QJsonObject& song)
{
    int songId = song["id"].toInt();
    m_library->updateSong(songId, song);
    updateSongList();
    showStatusMessage("歌曲更新成功");
}

void MainWindow::onSongDeleted(int songId)
{
    m_library->removeSong(songId);
    updateSongList();
    showStatusMessage("歌曲已删除");
}

void MainWindow::onLyricsReceived(const QJsonObject& lyrics)
{
    QString content = lyrics["content"].toString();
    int offset = lyrics["offset"].toInt();
    m_lyricsWidget->setLyrics(content);
    m_lyricsWidget->setOffset(offset);
    m_lyricsOffsetLabel->setText(QString("偏移: %1ms").arg(offset));
}

void MainWindow::onLyricsNotFound(int songId)
{
    Q_UNUSED(songId);
    m_lyricsWidget->clear();
}

void MainWindow::onPlaylistsReceived(const QJsonArray& playlists)
{
    m_playlistManager->loadFromJson(playlists);
    updatePlaylistTree();
}

void MainWindow::onPlaylistReceived(const QJsonObject& playlist)
{
    // Set as current playlist and start playing
    Playlist* pl = Playlist::fromJson(playlist, m_playlistManager);
    m_playlistManager->setPlayQueue(pl->songs());
    
    if (!pl->songs().isEmpty()) {
        playSong(pl->songs().first());
    }
}

void MainWindow::onSettingsReceived(const QJsonObject& settings)
{
    SettingsManager::instance()->loadFromServer(settings);
    
    // Apply settings
    m_player->setVolume(SettingsManager::instance()->volume());
    m_volumeSlider->setValue(SettingsManager::instance()->volume());
    m_player->setPlayMode(SettingsManager::instance()->playMode());
    updatePlayModeButton();
}

void MainWindow::onPlaybackStateReceived(const QJsonObject& state)
{
    // Restore last playback state
    if (state.contains("song") && !state["song"].isNull()) {
        QJsonObject songJson = state["song"].toObject();
        int songId = songJson["id"].toInt();
        SongItem* song = m_library->getSong(songId);
        if (song) {
            m_currentSong = song;
            updateNowPlaying(song);
            m_player->setSource(song->filePath());
            
            int position = state["position"].toInt();
            if (position > 0) {
                m_player->setPosition(position * 1000);  // Convert to ms
            }
        }
    }
}

void MainWindow::onNetworkError(const QString& error)
{
    showStatusMessage("网络错误: " + error);
}

// === Tray Slots ===

void MainWindow::onTrayActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick) {
        showNormal();
        activateWindow();
    }
}

// === Timer Slots ===

void MainWindow::onAutoSaveTimer()
{
    savePlaybackState();
}

void MainWindow::onLyricsUpdateTimer()
{
    if (m_player->isPlaying()) {
        m_lyricsWidget->setPosition(m_player->position());
    }
}

// === Helper Methods ===

void MainWindow::playSong(SongItem* song)
{
    if (!song) return;
    
    m_currentSong = song;
    m_player->setSource(song->filePath());
    m_player->play();
    
    updateNowPlaying(song);
    
    // Load lyrics
    NetworkManager::instance()->getLyrics(song->id());
    
    // Record play
    NetworkManager::instance()->recordPlay(song->id());
    
    // Update tray
    m_systemTray->updateToolTip(song->title(), song->artist());
    if (SettingsManager::instance()->showNotifications()) {
        m_systemTray->showNowPlaying(song->title(), song->artist());
    }
}

void MainWindow::updateNowPlaying(SongItem* song)
{
    if (song) {
        m_nowPlayingLabel->setText(song->displayTitle());
        m_nowPlayingArtist->setText(song->displayArtist());
    } else {
        m_nowPlayingLabel->setText("未在播放");
        m_nowPlayingArtist->setText("");
    }
}

void MainWindow::updatePlaybackUI()
{
    if (m_player->isPlaying()) {
        m_playPauseButton->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    } else {
        m_playPauseButton->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    }
}

void MainWindow::updateSongList()
{
    m_songListWidget->clear();
    
    QString search = m_searchEdit->text().trimmed();
    QList<SongItem*> songs;
    
    if (search.isEmpty()) {
        songs = m_library->allSongs();
    } else {
        songs = m_library->search(search);
    }
    
    for (SongItem* song : songs) {
        QListWidgetItem* item = new QListWidgetItem();
        item->setText(QString("%1 - %2").arg(song->displayTitle(), song->displayArtist()));
        item->setData(Qt::UserRole, song->id());
        
        if (song->hasLyrics()) {
            item->setIcon(style()->standardIcon(QStyle::SP_FileDialogContentsView));
        }
        
        m_songListWidget->addItem(item);
    }
}

void MainWindow::updatePlaylistTree()
{
    m_playlistTree->clear();
    
    for (Playlist* playlist : m_playlistManager->allPlaylists()) {
        QTreeWidgetItem* item = new QTreeWidgetItem();
        item->setText(0, playlist->name());
        item->setData(0, Qt::UserRole, playlist->id());
        item->setToolTip(0, QString("%1 首歌曲").arg(playlist->songCount()));
        m_playlistTree->addTopLevelItem(item);
    }
}

void MainWindow::updatePlayModeButton()
{
    switch (m_player->playMode()) {
        case PlayMode::Sequential:
            m_playModeButton->setText("顺序");
            m_playModeButton->setToolTip("顺序播放");
            break;
        case PlayMode::LoopAll:
            m_playModeButton->setText("循环");
            m_playModeButton->setToolTip("列表循环");
            break;
        case PlayMode::LoopOne:
            m_playModeButton->setText("单曲");
            m_playModeButton->setToolTip("单曲循环");
            break;
        case PlayMode::Shuffle:
            m_playModeButton->setText("随机");
            m_playModeButton->setToolTip("随机播放");
            break;
    }
}

QString MainWindow::formatTime(qint64 ms) const
{
    int secs = ms / 1000;
    int mins = secs / 60;
    secs = secs % 60;
    return QString("%1:%2").arg(mins).arg(secs, 2, 10, QChar('0'));
}

void MainWindow::showStatusMessage(const QString& message, int timeout)
{
    statusBar()->showMessage(message, timeout);
}

void MainWindow::showError(const QString& title, const QString& message)
{
    QMessageBox::warning(this, title, message);
}

void MainWindow::loadSettings()
{
    SettingsManager* settings = SettingsManager::instance();
    
    // Restore window geometry
    QByteArray geometry = settings->windowGeometry();
    if (!geometry.isEmpty()) {
        restoreGeometry(geometry);
    }
    
    QByteArray state = settings->windowState();
    if (!state.isEmpty()) {
        restoreState(state);
    }
    
    // Apply settings
    m_player->setVolume(settings->volume());
    m_volumeSlider->setValue(settings->volume());
    m_player->setPlayMode(settings->playMode());
    updatePlayModeButton();
}

void MainWindow::saveSettings()
{
    SettingsManager* settings = SettingsManager::instance();
    settings->setWindowGeometry(saveGeometry());
    settings->setWindowState(saveState());
}

void MainWindow::savePlaybackState()
{
    if (m_currentSong) {
        NetworkManager::instance()->savePlaybackState(
            m_currentSong->id(),
            m_player->position() / 1000,  // Convert to seconds
            m_player->volume(),
            m_player->playModeString()
        );
    }
}

void MainWindow::restorePlaybackState()
{
    NetworkManager::instance()->getPlaybackState();
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (SettingsManager::instance()->minimizeToTray()) {
        hide();
        event->ignore();
    } else {
        saveSettings();
        savePlaybackState();
        event->accept();
    }
}

void MainWindow::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::WindowStateChange) {
        if (isMinimized() && SettingsManager::instance()->minimizeToTray()) {
            hide();
        }
    }
    QMainWindow::changeEvent(event);
}
