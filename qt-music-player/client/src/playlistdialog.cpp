/**
 * PlaylistDialog Implementation
 * Dialog for creating/editing playlists
 */

#include "playlistdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>

PlaylistDialog::PlaylistDialog(QWidget *parent)
    : QDialog(parent)
    , ui(nullptr)
    , m_isEditMode(false)
    , m_isLoading(false)
{
    setupUI();
    connectSignals();
}

PlaylistDialog::~PlaylistDialog()
{
}

void PlaylistDialog::setupUI()
{
    setWindowTitle("创建播放列表");
    setMinimumSize(400, 300);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // Form layout
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(10);
    
    // Name
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("输入播放列表名称");
    m_nameEdit->setMaxLength(100);
    formLayout->addRow("名称:", m_nameEdit);
    
    // Description
    m_descriptionEdit = new QPlainTextEdit(this);
    m_descriptionEdit->setPlaceholderText("输入描述（可选）");
    m_descriptionEdit->setMaximumHeight(100);
    formLayout->addRow("描述:", m_descriptionEdit);
    
    mainLayout->addLayout(formLayout);
    
    // Public checkbox
    m_publicCheck = new QCheckBox("公开播放列表", this);
    m_publicCheck->setToolTip("公开的播放列表可以被其他用户看到");
    mainLayout->addWidget(m_publicCheck);
    
    // Error label
    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: #e74c3c;");
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    mainLayout->addWidget(m_errorLabel);
    
    mainLayout->addStretch();
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_cancelButton = new QPushButton("取消", this);
    m_okButton = new QPushButton("创建", this);
    m_okButton->setDefault(true);
    m_okButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #3498db;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 20px;"
        "  border-radius: 4px;"
        "}"
        "QPushButton:hover { background-color: #2980b9; }"
        "QPushButton:disabled { background-color: #7f8c8d; }"
    );
    
    buttonLayout->addWidget(m_cancelButton);
    buttonLayout->addWidget(m_okButton);
    mainLayout->addLayout(buttonLayout);
    
    // Focus on name
    m_nameEdit->setFocus();
}

void PlaylistDialog::connectSignals()
{
    connect(m_okButton, &QPushButton::clicked, this, &PlaylistDialog::onOkClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_nameEdit, &QLineEdit::textChanged, this, &PlaylistDialog::onInputChanged);
    
    // Enter key handling
    connect(m_nameEdit, &QLineEdit::returnPressed, this, &PlaylistDialog::onOkClicked);
}

QString PlaylistDialog::name() const
{
    return m_nameEdit->text().trimmed();
}

QString PlaylistDialog::description() const
{
    return m_descriptionEdit->toPlainText().trimmed();
}

bool PlaylistDialog::isPublic() const
{
    return m_publicCheck->isChecked();
}

void PlaylistDialog::setName(const QString& name)
{
    m_nameEdit->setText(name);
}

void PlaylistDialog::setDescription(const QString& description)
{
    m_descriptionEdit->setPlainText(description);
}

void PlaylistDialog::setPublic(bool isPublic)
{
    m_publicCheck->setChecked(isPublic);
}

void PlaylistDialog::setEditMode(bool edit)
{
    m_isEditMode = edit;
    setWindowTitle(edit ? "编辑播放列表" : "创建播放列表");
    m_okButton->setText(edit ? "保存" : "创建");
}

bool PlaylistDialog::isEditMode() const
{
    return m_isEditMode;
}

void PlaylistDialog::setLoading(bool loading)
{
    m_isLoading = loading;
    m_okButton->setEnabled(!loading);
    m_cancelButton->setEnabled(!loading);
    m_nameEdit->setEnabled(!loading);
    m_descriptionEdit->setEnabled(!loading);
    m_publicCheck->setEnabled(!loading);
    
    if (loading) {
        setCursor(Qt::WaitCursor);
    } else {
        setCursor(Qt::ArrowCursor);
    }
}

void PlaylistDialog::showError(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
}

void PlaylistDialog::onOkClicked()
{
    if (!validateInput()) {
        return;
    }
    
    emit playlistReady(name(), description(), isPublic());
    accept();
}

void PlaylistDialog::onInputChanged()
{
    m_errorLabel->hide();
}

bool PlaylistDialog::validateInput()
{
    if (name().isEmpty()) {
        showError("请输入播放列表名称");
        m_nameEdit->setFocus();
        return false;
    }
    
    if (name().length() > 100) {
        showError("播放列表名称不能超过100个字符");
        m_nameEdit->setFocus();
        return false;
    }
    
    return true;
}
