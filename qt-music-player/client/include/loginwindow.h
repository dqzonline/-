#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>

namespace Ui {
class LoginWindow;
}

/**
 * @brief LoginWindow - User login dialog
 */
class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();
    
    // Input accessors
    QString username() const;
    QString password() const;
    bool rememberMe() const;
    
    // Set initial values
    void setUsername(const QString& username);
    void setRememberMe(bool remember);
    
    // UI state
    void setLoading(bool loading);
    void showError(const QString& message);
    void clearError();

signals:
    void loginRequested(const QString& username, const QString& password);
    void registerRequested();
    void forgotPasswordRequested();

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onInputChanged();

private:
    void setupUI();
    void connectSignals();
    bool validateInput();

private:
    Ui::LoginWindow *ui;
    
    // Manual UI elements (if not using .ui file)
    QLineEdit* m_usernameEdit;
    QLineEdit* m_passwordEdit;
    QCheckBox* m_rememberCheck;
    QPushButton* m_loginButton;
    QPushButton* m_registerButton;
    QLabel* m_errorLabel;
    QLabel* m_serverLabel;
    
    bool m_isLoading;
};

#endif // LOGINWINDOW_H
