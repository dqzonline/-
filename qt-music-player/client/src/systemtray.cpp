/**
 * SystemTray Implementation
 * System tray icon and menu management
 */

#include "systemtray.h"
#include <QApplication>

SystemTray::SystemTray(QObject *parent)
    : QObject(parent)
    , m_trayIcon(new QSystemTrayIcon(this))
    , m_menu(new QMenu())
    , m_isPlaying(false)
{
    // Create icons
    m_defaultIcon = QIcon(":/icons/app.png");
    m_playingIcon = QIcon(":/icons/playing.png");
    m_pausedIcon = QIcon(":/icons/paused.png");
    
    // Use default icon if custom icons not available
    if (m_defaultIcon.isNull()) {
        m_defaultIcon = QApplication::style()->standardIcon(QStyle::SP_MediaVolume);
        m_playingIcon = QApplication::style()->standardIcon(QStyle::SP_MediaPlay);
        m_pausedIcon = QApplication::style()->standardIcon(QStyle::SP_MediaPause);
    }
    
    m_trayIcon->setIcon(m_defaultIcon);
    m_trayIcon->setToolTip("Qt Music Player");
    
    createMenu();
    
    // Connect signals
    connect(m_trayIcon, &QSystemTrayIcon::activated,
            this, &SystemTray::onActivated);
    connect(m_trayIcon, &QSystemTrayIcon::messageClicked,
            this, &SystemTray::messageClicked);
}

SystemTray::~SystemTray()
{
    delete m_menu;
}

void SystemTray::createMenu()
{
    // Play/Pause action
    m_playPauseAction = m_menu->addAction("播放");
    m_playPauseAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
    connect(m_playPauseAction, &QAction::triggered, this, &SystemTray::onPlayPauseAction);
    
    // Stop action
    m_stopAction = m_menu->addAction("停止");
    m_stopAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaStop));
    connect(m_stopAction, &QAction::triggered, this, &SystemTray::stopClicked);
    
    m_menu->addSeparator();
    
    // Previous action
    m_previousAction = m_menu->addAction("上一曲");
    m_previousAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSkipBackward));
    connect(m_previousAction, &QAction::triggered, this, &SystemTray::previousClicked);
    
    // Next action
    m_nextAction = m_menu->addAction("下一曲");
    m_nextAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaSkipForward));
    connect(m_nextAction, &QAction::triggered, this, &SystemTray::nextClicked);
    
    m_separatorAction = m_menu->addSeparator();
    
    // Show window action
    m_showAction = m_menu->addAction("显示主窗口");
    connect(m_showAction, &QAction::triggered, this, &SystemTray::showWindowClicked);
    
    m_menu->addSeparator();
    
    // Quit action
    m_quitAction = m_menu->addAction("退出");
    m_quitAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogCloseButton));
    connect(m_quitAction, &QAction::triggered, this, &SystemTray::quitClicked);
    
    m_trayIcon->setContextMenu(m_menu);
}

void SystemTray::show()
{
    m_trayIcon->show();
}

void SystemTray::hide()
{
    m_trayIcon->hide();
}

bool SystemTray::isVisible() const
{
    return m_trayIcon->isVisible();
}

void SystemTray::setIcon(const QIcon& icon)
{
    m_trayIcon->setIcon(icon);
}

void SystemTray::setDefaultIcon()
{
    m_trayIcon->setIcon(m_defaultIcon);
}

void SystemTray::setPlayingIcon()
{
    m_trayIcon->setIcon(m_playingIcon);
}

void SystemTray::setPausedIcon()
{
    m_trayIcon->setIcon(m_pausedIcon);
}

void SystemTray::setToolTip(const QString& tip)
{
    m_trayIcon->setToolTip(tip);
}

void SystemTray::updateToolTip(const QString& songTitle, const QString& artist)
{
    QString tooltip = "Qt Music Player";
    
    if (!songTitle.isEmpty()) {
        tooltip = songTitle;
        if (!artist.isEmpty()) {
            tooltip += " - " + artist;
        }
        
        if (m_isPlaying) {
            tooltip += " [播放中]";
        } else {
            tooltip += " [已暂停]";
        }
    }
    
    setToolTip(tooltip);
}

void SystemTray::showMessage(const QString& title, const QString& message,
                             QSystemTrayIcon::MessageIcon icon, int timeout)
{
    m_trayIcon->showMessage(title, message, icon, timeout);
}

void SystemTray::showNowPlaying(const QString& title, const QString& artist)
{
    QString message = title;
    if (!artist.isEmpty()) {
        message += "\n" + artist;
    }
    showMessage("正在播放", message, QSystemTrayIcon::Information, 3000);
}

void SystemTray::setPlayingState(bool playing)
{
    m_isPlaying = playing;
    updatePlayPauseAction();
    
    if (playing) {
        setPlayingIcon();
    } else {
        setPausedIcon();
    }
}

bool SystemTray::isPlaying() const
{
    return m_isPlaying;
}

QMenu* SystemTray::contextMenu() const
{
    return m_menu;
}

void SystemTray::addAction(QAction* action)
{
    m_menu->insertAction(m_separatorAction, action);
}

void SystemTray::insertAction(QAction* before, QAction* action)
{
    m_menu->insertAction(before, action);
}

void SystemTray::onActivated(QSystemTrayIcon::ActivationReason reason)
{
    emit activated(reason);
    
    switch (reason) {
        case QSystemTrayIcon::DoubleClick:
            emit showWindowClicked();
            break;
        case QSystemTrayIcon::Trigger:
            // Single click - could toggle play/pause
            break;
        case QSystemTrayIcon::MiddleClick:
            emit playPauseClicked();
            break;
        default:
            break;
    }
}

void SystemTray::onPlayPauseAction()
{
    if (m_isPlaying) {
        emit pauseClicked();
    } else {
        emit playClicked();
    }
    emit playPauseClicked();
}

void SystemTray::updatePlayPauseAction()
{
    if (m_isPlaying) {
        m_playPauseAction->setText("暂停");
        m_playPauseAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPause));
    } else {
        m_playPauseAction->setText("播放");
        m_playPauseAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
    }
}
