#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

namespace Ui {
class RegisterWindow;
}

/**
 * @brief RegisterWindow - User registration dialog
 */
class RegisterWindow : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterWindow(QWidget *parent = nullptr);
    ~RegisterWindow();
    
    // Input accessors
    QString username() const;
    QString password() const;
    QString email() const;
    
    // UI state
    void setLoading(bool loading);
    void showError(const QString& message);
    void clearError();
    void showSuccess(const QString& message);

signals:
    void registerRequested(const QString& username, const QString& password, const QString& email);
    void loginRequested();

private slots:
    void onRegisterClicked();
    void onLoginClicked();
    void onInputChanged();
    void validatePassword();

private:
    void setupUI();
    void connectSignals();
    bool validateInput();
    bool validateUsername();
    bool validateEmail();

private:
    Ui::RegisterWindow *ui;
    
    // UI elements
    QLineEdit* m_usernameEdit;
    QLineEdit* m_emailEdit;
    QLineEdit* m_passwordEdit;
    QLineEdit* m_confirmPasswordEdit;
    QPushButton* m_registerButton;
    QPushButton* m_loginButton;
    QLabel* m_errorLabel;
    QLabel* m_passwordStrengthLabel;
    
    bool m_isLoading;
};

#endif // REGISTERWINDOW_H
