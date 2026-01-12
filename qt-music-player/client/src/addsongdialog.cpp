/**
 * AddSongDialog Implementation
 * Dialog for adding a new song
 */

#include "addsongdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QFileInfo>

AddSongDialog::AddSongDialog(QWidget *parent)
    : QDialog(parent)
    , ui(nullptr)
    , m_isEditMode(false)
    , m_isLoading(false)
{
    setupUI();
    connectSignals();
}

AddSongDialog::~AddSongDialog()
{
}

void AddSongDialog::setupUI()
{
    setWindowTitle("添加歌曲");
    setMinimumSize(450, 350);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // Form layout
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(10);
    
    // File path with browse button
    QHBoxLayout* fileLayout = new QHBoxLayout();
    m_filePathEdit = new QLineEdit(this);
    m_filePathEdit->setPlaceholderText("选择音频文件或输入路径");
    m_browseButton = new QPushButton("浏览...", this);
    m_browseButton->setMaximumWidth(80);
    fileLayout->addWidget(m_filePathEdit);
    fileLayout->addWidget(m_browseButton);
    formLayout->addRow("文件路径:", fileLayout);
    
    // Title
    m_titleEdit = new QLineEdit(this);
    m_titleEdit->setPlaceholderText("歌曲标题");
    formLayout->addRow("标题:", m_titleEdit);
    
    // Artist
    m_artistEdit = new QLineEdit(this);
    m_artistEdit->setPlaceholderText("艺术家（可选）");
    formLayout->addRow("艺术家:", m_artistEdit);
    
    // Album
    m_albumEdit = new QLineEdit(this);
    m_albumEdit->setPlaceholderText("专辑（可选）");
    formLayout->addRow("专辑:", m_albumEdit);
    
    // Duration
    QHBoxLayout* durationLayout = new QHBoxLayout();
    m_durationMinutes = new QSpinBox(this);
    m_durationMinutes->setRange(0, 999);
    m_durationMinutes->setSuffix(" 分");
    m_durationSeconds = new QSpinBox(this);
    m_durationSeconds->setRange(0, 59);
    m_durationSeconds->setSuffix(" 秒");
    durationLayout->addWidget(m_durationMinutes);
    durationLayout->addWidget(m_durationSeconds);
    durationLayout->addStretch();
    formLayout->addRow("时长:", durationLayout);
    
    mainLayout->addLayout(formLayout);
    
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
    m_okButton = new QPushButton("确定", this);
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
}

void AddSongDialog::connectSignals()
{
    connect(m_browseButton, &QPushButton::clicked, this, &AddSongDialog::onBrowseClicked);
    connect(m_okButton, &QPushButton::clicked, this, &AddSongDialog::onOkClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_filePathEdit, &QLineEdit::textChanged, this, &AddSongDialog::onFileSelected);
}

QString AddSongDialog::title() const
{
    return m_titleEdit->text().trimmed();
}

QString AddSongDialog::artist() const
{
    return m_artistEdit->text().trimmed();
}

QString AddSongDialog::album() const
{
    return m_albumEdit->text().trimmed();
}

QString AddSongDialog::filePath() const
{
    return m_filePathEdit->text().trimmed();
}

int AddSongDialog::duration() const
{
    return m_durationMinutes->value() * 60 + m_durationSeconds->value();
}

void AddSongDialog::setTitle(const QString& title)
{
    m_titleEdit->setText(title);
}

void AddSongDialog::setArtist(const QString& artist)
{
    m_artistEdit->setText(artist);
}

void AddSongDialog::setAlbum(const QString& album)
{
    m_albumEdit->setText(album);
}

void AddSongDialog::setFilePath(const QString& path)
{
    m_filePathEdit->setText(path);
}

void AddSongDialog::setDuration(int seconds)
{
    m_durationMinutes->setValue(seconds / 60);
    m_durationSeconds->setValue(seconds % 60);
}

void AddSongDialog::setEditMode(bool edit)
{
    m_isEditMode = edit;
    setWindowTitle(edit ? "编辑歌曲" : "添加歌曲");
    m_okButton->setText(edit ? "保存" : "添加");
}

bool AddSongDialog::isEditMode() const
{
    return m_isEditMode;
}

void AddSongDialog::setLoading(bool loading)
{
    m_isLoading = loading;
    m_okButton->setEnabled(!loading);
    m_cancelButton->setEnabled(!loading);
    
    if (loading) {
        setCursor(Qt::WaitCursor);
    } else {
        setCursor(Qt::ArrowCursor);
    }
}

void AddSongDialog::showError(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
}

void AddSongDialog::onBrowseClicked()
{
    QString filter = "音频文件 (*.mp3 *.wav *.flac *.aac *.ogg *.m4a *.wma);;所有文件 (*)";
    QString path = QFileDialog::getOpenFileName(this, "选择音频文件", QString(), filter);
    
    if (!path.isEmpty()) {
        m_filePathEdit->setText(path);
    }
}

void AddSongDialog::onOkClicked()
{
    if (!validateInput()) {
        return;
    }
    
    emit songDataReady(title(), artist(), album(), filePath(), duration());
    accept();
}

void AddSongDialog::onFileSelected(const QString& path)
{
    m_errorLabel->hide();
    
    if (path.isEmpty()) return;
    
    QFileInfo fileInfo(path);
    
    // Auto-fill title from filename if empty
    if (m_titleEdit->text().isEmpty() && fileInfo.exists()) {
        QString baseName = fileInfo.completeBaseName();
        
        // Try to parse "Artist - Title" format
        if (baseName.contains(" - ")) {
            QStringList parts = baseName.split(" - ", Qt::SkipEmptyParts);
            if (parts.count() >= 2) {
                m_artistEdit->setText(parts[0].trimmed());
                m_titleEdit->setText(parts[1].trimmed());
            } else {
                m_titleEdit->setText(baseName);
            }
        } else {
            m_titleEdit->setText(baseName);
        }
    }
}

void AddSongDialog::parseAudioMetadata(const QString& filePath)
{
    Q_UNUSED(filePath);
    // TODO: Use a library like TagLib to parse audio metadata
}

bool AddSongDialog::validateInput()
{
    if (filePath().isEmpty()) {
        showError("请选择或输入文件路径");
        m_filePathEdit->setFocus();
        return false;
    }
    
    if (title().isEmpty()) {
        showError("请输入歌曲标题");
        m_titleEdit->setFocus();
        return false;
    }
    
    return true;
}

QString AddSongDialog::formatDuration(int seconds) const
{
    int mins = seconds / 60;
    int secs = seconds % 60;
    return QString("%1:%2").arg(mins).arg(secs, 2, 10, QChar('0'));
}
