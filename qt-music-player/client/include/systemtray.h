#ifndef SYSTEMTRAY_H
#define SYSTEMTRAY_H

#include <QObject>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>

/**
 * @brief SystemTray - System tray icon and menu management
 */
class SystemTray : public QObject
{
    Q_OBJECT

public:
    explicit SystemTray(QObject *parent = nullptr);
    ~SystemTray();
    
    // Visibility
    void show();
    void hide();
    bool isVisible() const;
    
    // Icon
    void setIcon(const QIcon& icon);
    void setDefaultIcon();
    void setPlayingIcon();
    void setPausedIcon();
    
    // Tooltip
    void setToolTip(const QString& tip);
    void updateToolTip(const QString& songTitle, const QString& artist = "");
    
    // Notifications
    void showMessage(const QString& title, const QString& message,
                     QSystemTrayIcon::MessageIcon icon = QSystemTrayIcon::Information,
                     int timeout = 3000);
    void showNowPlaying(const QString& title, const QString& artist);
    
    // State
    void setPlayingState(bool playing);
    bool isPlaying() const;
    
    // Menu customization
    QMenu* contextMenu() const;
    void addAction(QAction* action);
    void insertAction(QAction* before, QAction* action);

signals:
    // User actions
    void playClicked();
    void pauseClicked();
    void playPauseClicked();
    void stopClicked();
    void nextClicked();
    void previousClicked();
    void quitClicked();
    void showWindowClicked();
    void volumeUpClicked();
    void volumeDownClicked();
    void muteClicked();
    
    // System tray events
    void activated(QSystemTrayIcon::ActivationReason reason);
    void messageClicked();

private slots:
    void onActivated(QSystemTrayIcon::ActivationReason reason);
    void onPlayPauseAction();

private:
    void createMenu();
    void updatePlayPauseAction();

private:
    QSystemTrayIcon* m_trayIcon;
    QMenu* m_menu;
    
    // Menu actions
    QAction* m_playPauseAction;
    QAction* m_stopAction;
    QAction* m_nextAction;
    QAction* m_previousAction;
    QAction* m_separatorAction;
    QAction* m_showAction;
    QAction* m_quitAction;
    
    // State
    bool m_isPlaying;
    
    // Icons
    QIcon m_defaultIcon;
    QIcon m_playingIcon;
    QIcon m_pausedIcon;
};

#endif // SYSTEMTRAY_H
