/**
 * LoginWindow Implementation
 * User login dialog
 */

#include "loginwindow.h"
#include "settingsmanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QKeyEvent>

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent)
    , ui(nullptr)
    , m_isLoading(false)
{
    setupUI();
    connectSignals();
    
    // Set focus to username field
    m_usernameEdit->setFocus();
}

LoginWindow::~LoginWindow()
{
}

void LoginWindow::setupUI()
{
    setWindowTitle("登录 - Qt Music Player");
    setFixedSize(400, 350);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(40, 30, 40, 30);
    
    // Title
    QLabel* titleLabel = new QLabel("Qt Music Player", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    // Subtitle
    QLabel* subtitleLabel = new QLabel("请登录您的账户", this);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setStyleSheet("color: gray;");
    mainLayout->addWidget(subtitleLabel);
    
    mainLayout->addSpacing(20);
    
    // Form layout
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(10);
    
    // Username
    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_usernameEdit->setMinimumHeight(35);
    formLayout->addRow("用户名:", m_usernameEdit);
    
    // Password
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setMinimumHeight(35);
    formLayout->addRow("密码:", m_passwordEdit);
    
    mainLayout->addLayout(formLayout);
    
    // Remember me
    m_rememberCheck = new QCheckBox("记住登录状态", this);
    mainLayout->addWidget(m_rememberCheck);
    
    // Error label
    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: #e74c3c;");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    mainLayout->addWidget(m_errorLabel);
    
    mainLayout->addSpacing(10);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    m_loginButton = new QPushButton("登录", this);
    m_loginButton->setMinimumHeight(40);
    m_loginButton->setDefault(true);
    m_loginButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background-color: #2980b9;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #2472a4;"
        "}"
        "QPushButton:disabled {"
        "  background-color: #7f8c8d;"
        "}"
    );
    
    m_registerButton = new QPushButton("注册新账户", this);
    m_registerButton->setMinimumHeight(40);
    m_registerButton->setFlat(true);
    m_registerButton->setStyleSheet(
        "QPushButton {"
        "  color: #3498db;"
        "}"
        "QPushButton:hover {"
        "  color: #2980b9;"
        "  text-decoration: underline;"
        "}"
    );
    
    buttonLayout->addWidget(m_loginButton);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(m_registerButton);
    
    mainLayout->addStretch();
    
    // Server info
    m_serverLabel = new QLabel(this);
    m_serverLabel->setAlignment(Qt::AlignCenter);
    m_serverLabel->setStyleSheet("color: gray; font-size: 10px;");
    QString serverUrl = SettingsManager::instance()->serverUrl();
    m_serverLabel->setText("服务器: " + serverUrl);
    mainLayout->addWidget(m_serverLabel);
}

void LoginWindow::connectSignals()
{
    connect(m_loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(m_registerButton, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    connect(m_usernameEdit, &QLineEdit::textChanged, this, &LoginWindow::onInputChanged);
    connect(m_passwordEdit, &QLineEdit::textChanged, this, &LoginWindow::onInputChanged);
    
    // Enter key handling
    connect(m_usernameEdit, &QLineEdit::returnPressed, [this]() {
        m_passwordEdit->setFocus();
    });
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
}

QString LoginWindow::username() const
{
    return m_usernameEdit->text().trimmed();
}

QString LoginWindow::password() const
{
    return m_passwordEdit->text();
}

bool LoginWindow::rememberMe() const
{
    return m_rememberCheck->isChecked();
}

void LoginWindow::setUsername(const QString& username)
{
    m_usernameEdit->setText(username);
    if (!username.isEmpty()) {
        m_passwordEdit->setFocus();
    }
}

void LoginWindow::setRememberMe(bool remember)
{
    m_rememberCheck->setChecked(remember);
}

void LoginWindow::setLoading(bool loading)
{
    m_isLoading = loading;
    m_loginButton->setEnabled(!loading);
    m_registerButton->setEnabled(!loading);
    m_usernameEdit->setEnabled(!loading);
    m_passwordEdit->setEnabled(!loading);
    m_rememberCheck->setEnabled(!loading);
    
    if (loading) {
        m_loginButton->setText("登录中...");
        setCursor(Qt::WaitCursor);
    } else {
        m_loginButton->setText("登录");
        setCursor(Qt::ArrowCursor);
    }
}

void LoginWindow::showError(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
}

void LoginWindow::clearError()
{
    m_errorLabel->clear();
    m_errorLabel->hide();
}

void LoginWindow::onLoginClicked()
{
    if (m_isLoading) return;
    
    clearError();
    
    if (!validateInput()) {
        return;
    }
    
    emit loginRequested(username(), password());
}

void LoginWindow::onRegisterClicked()
{
    emit registerRequested();
}

void LoginWindow::onInputChanged()
{
    clearError();
}

bool LoginWindow::validateInput()
{
    QString user = username();
    QString pass = password();
    
    if (user.isEmpty()) {
        showError("请输入用户名");
        m_usernameEdit->setFocus();
        return false;
    }
    
    if (user.length() < 3) {
        showError("用户名至少需要3个字符");
        m_usernameEdit->setFocus();
        return false;
    }
    
    if (pass.isEmpty()) {
        showError("请输入密码");
        m_passwordEdit->setFocus();
        return false;
    }
    
    if (pass.length() < 6) {
        showError("密码至少需要6个字符");
        m_passwordEdit->setFocus();
        return false;
    }
    
    return true;
}
