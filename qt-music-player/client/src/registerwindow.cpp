/**
 * RegisterWindow Implementation
 * User registration dialog
 */

#include "registerwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QRegularExpression>

RegisterWindow::RegisterWindow(QWidget *parent)
    : QDialog(parent)
    , ui(nullptr)
    , m_isLoading(false)
{
    setupUI();
    connectSignals();
}

RegisterWindow::~RegisterWindow()
{
}

void RegisterWindow::setupUI()
{
    setWindowTitle("注册 - Qt Music Player");
    setFixedSize(420, 450);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(40, 30, 40, 30);
    
    // Title
    QLabel* titleLabel = new QLabel("创建新账户", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    mainLayout->addWidget(titleLabel);
    
    mainLayout->addSpacing(20);
    
    // Form layout
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(10);
    
    // Username
    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("3-50个字符");
    m_usernameEdit->setMinimumHeight(35);
    formLayout->addRow("用户名:", m_usernameEdit);
    
    // Email
    m_emailEdit = new QLineEdit(this);
    m_emailEdit->setPlaceholderText("可选");
    m_emailEdit->setMinimumHeight(35);
    formLayout->addRow("邮箱:", m_emailEdit);
    
    // Password
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText("至少6个字符");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setMinimumHeight(35);
    formLayout->addRow("密码:", m_passwordEdit);
    
    // Confirm password
    m_confirmPasswordEdit = new QLineEdit(this);
    m_confirmPasswordEdit->setPlaceholderText("再次输入密码");
    m_confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    m_confirmPasswordEdit->setMinimumHeight(35);
    formLayout->addRow("确认密码:", m_confirmPasswordEdit);
    
    mainLayout->addLayout(formLayout);
    
    // Password strength indicator
    m_passwordStrengthLabel = new QLabel(this);
    m_passwordStrengthLabel->setStyleSheet("font-size: 11px;");
    mainLayout->addWidget(m_passwordStrengthLabel);
    
    // Error label
    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: #e74c3c;");
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    mainLayout->addWidget(m_errorLabel);
    
    mainLayout->addSpacing(10);
    
    // Buttons
    m_registerButton = new QPushButton("注册", this);
    m_registerButton->setMinimumHeight(40);
    m_registerButton->setDefault(true);
    m_registerButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 5px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background-color: #219a52;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #1e8449;"
        "}"
        "QPushButton:disabled {"
        "  background-color: #7f8c8d;"
        "}"
    );
    mainLayout->addWidget(m_registerButton);
    
    // Login link
    m_loginButton = new QPushButton("已有账户？点击登录", this);
    m_loginButton->setFlat(true);
    m_loginButton->setStyleSheet(
        "QPushButton {"
        "  color: #3498db;"
        "}"
        "QPushButton:hover {"
        "  color: #2980b9;"
        "  text-decoration: underline;"
        "}"
    );
    mainLayout->addWidget(m_loginButton);
    
    mainLayout->addStretch();
}

void RegisterWindow::connectSignals()
{
    connect(m_registerButton, &QPushButton::clicked, this, &RegisterWindow::onRegisterClicked);
    connect(m_loginButton, &QPushButton::clicked, this, &RegisterWindow::onLoginClicked);
    connect(m_usernameEdit, &QLineEdit::textChanged, this, &RegisterWindow::onInputChanged);
    connect(m_emailEdit, &QLineEdit::textChanged, this, &RegisterWindow::onInputChanged);
    connect(m_passwordEdit, &QLineEdit::textChanged, this, &RegisterWindow::validatePassword);
    connect(m_confirmPasswordEdit, &QLineEdit::textChanged, this, &RegisterWindow::onInputChanged);
}

QString RegisterWindow::username() const
{
    return m_usernameEdit->text().trimmed();
}

QString RegisterWindow::password() const
{
    return m_passwordEdit->text();
}

QString RegisterWindow::email() const
{
    return m_emailEdit->text().trimmed();
}

void RegisterWindow::setLoading(bool loading)
{
    m_isLoading = loading;
    m_registerButton->setEnabled(!loading);
    m_loginButton->setEnabled(!loading);
    m_usernameEdit->setEnabled(!loading);
    m_emailEdit->setEnabled(!loading);
    m_passwordEdit->setEnabled(!loading);
    m_confirmPasswordEdit->setEnabled(!loading);
    
    if (loading) {
        m_registerButton->setText("注册中...");
        setCursor(Qt::WaitCursor);
    } else {
        m_registerButton->setText("注册");
        setCursor(Qt::ArrowCursor);
    }
}

void RegisterWindow::showError(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->setStyleSheet("color: #e74c3c;");
    m_errorLabel->show();
}

void RegisterWindow::clearError()
{
    m_errorLabel->clear();
    m_errorLabel->hide();
}

void RegisterWindow::showSuccess(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->setStyleSheet("color: #27ae60;");
    m_errorLabel->show();
}

void RegisterWindow::onRegisterClicked()
{
    if (m_isLoading) return;
    
    clearError();
    
    if (!validateInput()) {
        return;
    }
    
    emit registerRequested(username(), password(), email());
}

void RegisterWindow::onLoginClicked()
{
    emit loginRequested();
    reject();
}

void RegisterWindow::onInputChanged()
{
    clearError();
}

void RegisterWindow::validatePassword()
{
    QString pass = password();
    
    if (pass.isEmpty()) {
        m_passwordStrengthLabel->clear();
        return;
    }
    
    int strength = 0;
    
    if (pass.length() >= 6) strength++;
    if (pass.length() >= 8) strength++;
    if (pass.contains(QRegularExpression("[A-Z]"))) strength++;
    if (pass.contains(QRegularExpression("[a-z]"))) strength++;
    if (pass.contains(QRegularExpression("[0-9]"))) strength++;
    if (pass.contains(QRegularExpression("[^A-Za-z0-9]"))) strength++;
    
    QString strengthText;
    QString color;
    
    if (strength <= 2) {
        strengthText = "密码强度: 弱";
        color = "#e74c3c";
    } else if (strength <= 4) {
        strengthText = "密码强度: 中";
        color = "#f39c12";
    } else {
        strengthText = "密码强度: 强";
        color = "#27ae60";
    }
    
    m_passwordStrengthLabel->setText(strengthText);
    m_passwordStrengthLabel->setStyleSheet(QString("color: %1; font-size: 11px;").arg(color));
}

bool RegisterWindow::validateInput()
{
    if (!validateUsername()) {
        return false;
    }
    
    if (!validateEmail()) {
        return false;
    }
    
    QString pass = password();
    QString confirmPass = m_confirmPasswordEdit->text();
    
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
    
    if (pass != confirmPass) {
        showError("两次输入的密码不一致");
        m_confirmPasswordEdit->setFocus();
        return false;
    }
    
    return true;
}

bool RegisterWindow::validateUsername()
{
    QString user = username();
    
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
    
    if (user.length() > 50) {
        showError("用户名不能超过50个字符");
        m_usernameEdit->setFocus();
        return false;
    }
    
    // Check for valid characters
    QRegularExpression validChars("^[a-zA-Z0-9_]+$");
    if (!validChars.match(user).hasMatch()) {
        showError("用户名只能包含字母、数字和下划线");
        m_usernameEdit->setFocus();
        return false;
    }
    
    return true;
}

bool RegisterWindow::validateEmail()
{
    QString mail = email();
    
    if (mail.isEmpty()) {
        return true;  // Email is optional
    }
    
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    if (!emailRegex.match(mail).hasMatch()) {
        showError("请输入有效的邮箱地址");
        m_emailEdit->setFocus();
        return false;
    }
    
    return true;
}
