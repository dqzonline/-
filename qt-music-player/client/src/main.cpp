/**
 * Qt Music Player - Main Entry Point
 * A cross-platform music player with Qt 5
 */

#include <QApplication>
#include <QTranslator>
#include <QLocale>
#include <QStyleFactory>
#include <QFont>

#include "mainwindow.h"
#include "loginwindow.h"
#include "networkmanager.h"
#include "settingsmanager.h"

int main(int argc, char *argv[])
{
    // Enable high DPI scaling
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    QApplication app(argc, argv);
    
    // Application info
    app.setApplicationName("Qt Music Player");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("QtMusicPlayer");
    app.setOrganizationDomain("qtmusicplayer.local");
    
    // Set application style
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Set default font
    QFont defaultFont = app.font();
    defaultFont.setPointSize(10);
    app.setFont(defaultFont);
    
    // Apply dark palette
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(42, 42, 42));
    darkPalette.setColor(QPalette::AlternateBase, QColor(66, 66, 66));
    darkPalette.setColor(QPalette::ToolTipBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(127, 127, 127));
    darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(127, 127, 127));
    app.setPalette(darkPalette);
    
    // Initialize managers
    SettingsManager* settings = SettingsManager::instance();
    NetworkManager* network = NetworkManager::instance();
    
    // Set server URL
    QString serverUrl = settings->serverUrl();
    if (serverUrl.isEmpty()) {
        serverUrl = "http://localhost:5000";
        settings->setServerUrl(serverUrl);
    }
    network->setServerUrl(serverUrl);
    
    // Check for saved login
    QString savedToken = settings->savedToken();
    QString savedUsername = settings->savedUsername();
    
    MainWindow* mainWindow = nullptr;
    
    if (!savedToken.isEmpty() && settings->rememberLogin()) {
        // Try to use saved token
        network->setAuthToken(savedToken);
        network->setRefreshToken(settings->savedRefreshToken());
        
        // Create main window directly
        mainWindow = new MainWindow();
        mainWindow->show();
        mainWindow->loadUserData();
    } else {
        // Show login window
        LoginWindow loginWindow;
        loginWindow.setUsername(savedUsername);
        loginWindow.setRememberMe(settings->rememberLogin());
        
        // Connect login signals
        QObject::connect(&loginWindow, &LoginWindow::loginRequested,
            [&loginWindow](const QString& username, const QString& password) {
                loginWindow.setLoading(true);
                NetworkManager::instance()->login(username, password);
            });
        
        QObject::connect(&loginWindow, &LoginWindow::registerRequested,
            [&loginWindow]() {
                // TODO: Show register window
                loginWindow.accept();
            });
        
        // Connect network signals
        QObject::connect(network, &NetworkManager::loginSuccess,
            [&loginWindow, &mainWindow, settings](const QJsonObject& user) {
                loginWindow.setLoading(false);
                
                // Save credentials if remember me is checked
                if (loginWindow.rememberMe()) {
                    settings->setSavedUsername(loginWindow.username());
                    settings->setSavedToken(NetworkManager::instance()->authToken());
                    settings->setRememberLogin(true);
                }
                
                // Create and show main window
                mainWindow = new MainWindow();
                mainWindow->setUser(user);
                mainWindow->show();
                mainWindow->loadUserData();
                
                loginWindow.accept();
            });
        
        QObject::connect(network, &NetworkManager::loginFailed,
            [&loginWindow](const QString& error) {
                loginWindow.setLoading(false);
                loginWindow.showError(error);
            });
        
        // Show login window
        if (loginWindow.exec() != QDialog::Accepted) {
            return 0;  // User cancelled
        }
    }
    
    // Run application
    int result = app.exec();
    
    // Cleanup
    if (mainWindow) {
        delete mainWindow;
    }
    
    return result;
}
