/**
 * AddLyricsDialog Implementation
 * Dialog for adding/editing LRC lyrics
 */

#include "addlyricsdialog.h"
#include "lrcparser.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

AddLyricsDialog::AddLyricsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(nullptr)
    , m_isEditMode(false)
    , m_isLoading(false)
{
    setupUI();
    connectSignals();
}

AddLyricsDialog::~AddLyricsDialog()
{
}

void AddLyricsDialog::setupUI()
{
    setWindowTitle("添加歌词");
    setMinimumSize(550, 500);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // Song info
    m_songInfoLabel = new QLabel(this);
    m_songInfoLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #3498db;");
    mainLayout->addWidget(m_songInfoLabel);
    
    // Toolbar
    QHBoxLayout* toolbarLayout = new QHBoxLayout();
    
    m_importButton = new QPushButton("导入LRC文件", this);
    m_insertTimeButton = new QPushButton("插入时间标签", this);
    m_previewButton = new QPushButton("预览", this);
    
    toolbarLayout->addWidget(m_importButton);
    toolbarLayout->addWidget(m_insertTimeButton);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(m_previewButton);
    
    mainLayout->addLayout(toolbarLayout);
    
    // Content editor
    QLabel* contentLabel = new QLabel("LRC歌词内容:", this);
    mainLayout->addWidget(contentLabel);
    
    m_contentEdit = new QPlainTextEdit(this);
    m_contentEdit->setPlaceholderText(
        "在此输入LRC格式歌词，例如：\n\n"
        "[ti:歌曲标题]\n"
        "[ar:艺术家]\n"
        "[al:专辑名]\n\n"
        "[00:00.00]歌词第一行\n"
        "[00:05.00]歌词第二行\n"
        "[00:10.00]...\n"
    );
    m_contentEdit->setMinimumHeight(200);
    m_contentEdit->setStyleSheet(
        "QPlainTextEdit {"
        "  font-family: 'Consolas', 'Monaco', monospace;"
        "  font-size: 12px;"
        "}"
    );
    mainLayout->addWidget(m_contentEdit);
    
    // Options row
    QHBoxLayout* optionsLayout = new QHBoxLayout();
    
    // Offset
    QLabel* offsetLabel = new QLabel("偏移量:", this);
    m_offsetSpin = new QSpinBox(this);
    m_offsetSpin->setRange(-10000, 10000);
    m_offsetSpin->setSuffix(" ms");
    m_offsetSpin->setToolTip("正值使歌词提前，负值使歌词延后");
    
    // Language
    QLabel* langLabel = new QLabel("语言:", this);
    m_languageCombo = new QComboBox(this);
    m_languageCombo->addItem("中文", "zh");
    m_languageCombo->addItem("英文", "en");
    m_languageCombo->addItem("日文", "ja");
    m_languageCombo->addItem("韩文", "ko");
    m_languageCombo->addItem("其他", "");
    m_languageCombo->setEditable(true);
    
    optionsLayout->addWidget(offsetLabel);
    optionsLayout->addWidget(m_offsetSpin);
    optionsLayout->addSpacing(20);
    optionsLayout->addWidget(langLabel);
    optionsLayout->addWidget(m_languageCombo);
    optionsLayout->addStretch();
    
    mainLayout->addLayout(optionsLayout);
    
    // Status/Error label
    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("color: gray; font-size: 11px;");
    mainLayout->addWidget(m_statusLabel);
    
    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: #e74c3c;");
    m_errorLabel->setWordWrap(true);
    m_errorLabel->hide();
    mainLayout->addWidget(m_errorLabel);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_cancelButton = new QPushButton("取消", this);
    m_okButton = new QPushButton("保存", this);
    m_okButton->setDefault(true);
    m_okButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #27ae60;"
        "  color: white;"
        "  border: none;"
        "  padding: 8px 20px;"
        "  border-radius: 4px;"
        "}"
        "QPushButton:hover { background-color: #219a52; }"
        "QPushButton:disabled { background-color: #7f8c8d; }"
    );
    
    buttonLayout->addWidget(m_cancelButton);
    buttonLayout->addWidget(m_okButton);
    mainLayout->addLayout(buttonLayout);
}

void AddLyricsDialog::connectSignals()
{
    connect(m_importButton, &QPushButton::clicked, this, &AddLyricsDialog::onImportClicked);
    connect(m_previewButton, &QPushButton::clicked, this, &AddLyricsDialog::onPreviewClicked);
    connect(m_insertTimeButton, &QPushButton::clicked, this, &AddLyricsDialog::insertTimestamp);
    connect(m_okButton, &QPushButton::clicked, this, &AddLyricsDialog::onOkClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_contentEdit, &QPlainTextEdit::textChanged, this, &AddLyricsDialog::onContentChanged);
}

QString AddLyricsDialog::content() const
{
    return m_contentEdit->toPlainText().trimmed();
}

int AddLyricsDialog::offset() const
{
    return m_offsetSpin->value();
}

QString AddLyricsDialog::language() const
{
    return m_languageCombo->currentData().toString();
}

void AddLyricsDialog::setContent(const QString& content)
{
    m_contentEdit->setPlainText(content);
}

void AddLyricsDialog::setOffset(int offsetMs)
{
    m_offsetSpin->setValue(offsetMs);
}

void AddLyricsDialog::setLanguage(const QString& language)
{
    int index = m_languageCombo->findData(language);
    if (index >= 0) {
        m_languageCombo->setCurrentIndex(index);
    } else {
        m_languageCombo->setEditText(language);
    }
}

void AddLyricsDialog::setSongInfo(const QString& title, const QString& artist)
{
    m_songTitle = title;
    m_songArtist = artist;
    
    QString info = title;
    if (!artist.isEmpty()) {
        info += " - " + artist;
    }
    m_songInfoLabel->setText(info);
}

void AddLyricsDialog::setEditMode(bool edit)
{
    m_isEditMode = edit;
    setWindowTitle(edit ? "编辑歌词" : "添加歌词");
}

bool AddLyricsDialog::isEditMode() const
{
    return m_isEditMode;
}

void AddLyricsDialog::setLoading(bool loading)
{
    m_isLoading = loading;
    m_okButton->setEnabled(!loading);
    m_cancelButton->setEnabled(!loading);
    m_contentEdit->setEnabled(!loading);
    
    if (loading) {
        setCursor(Qt::WaitCursor);
    } else {
        setCursor(Qt::ArrowCursor);
    }
}

void AddLyricsDialog::showError(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->setStyleSheet("color: #e74c3c;");
    m_errorLabel->show();
}

void AddLyricsDialog::showSuccess(const QString& message)
{
    m_errorLabel->setText(message);
    m_errorLabel->setStyleSheet("color: #27ae60;");
    m_errorLabel->show();
}

void AddLyricsDialog::onImportClicked()
{
    QString filter = "LRC文件 (*.lrc);;文本文件 (*.txt);;所有文件 (*)";
    QString path = QFileDialog::getOpenFileName(this, "导入歌词文件", QString(), filter);
    
    if (path.isEmpty()) return;
    
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        showError("无法打开文件: " + file.errorString());
        return;
    }
    
    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    QString content = stream.readAll();
    file.close();
    
    m_contentEdit->setPlainText(content);
    validateLrcFormat();
}

void AddLyricsDialog::onPreviewClicked()
{
    if (!validateInput()) {
        return;
    }
    
    LrcParser parser;
    if (parser.parse(content())) {
        QString preview;
        QList<LyricLine> lyrics = parser.lyrics();
        
        int count = qMin(10, lyrics.count());
        for (int i = 0; i < count; i++) {
            preview += QString("[%1] %2\n")
                .arg(LrcParser::formatTime(lyrics[i].time))
                .arg(lyrics[i].text);
        }
        
        if (lyrics.count() > 10) {
            preview += QString("\n... 共 %1 行歌词").arg(lyrics.count());
        }
        
        QMessageBox::information(this, "歌词预览", preview);
    } else {
        showError("歌词格式无效，请检查LRC格式是否正确");
    }
}

void AddLyricsDialog::onOkClicked()
{
    if (!validateInput()) {
        return;
    }
    
    emit lyricsReady(content(), offset(), language());
    accept();
}

void AddLyricsDialog::onContentChanged()
{
    m_errorLabel->hide();
    validateLrcFormat();
}

void AddLyricsDialog::validateLrcFormat()
{
    QString text = content();
    
    if (text.isEmpty()) {
        m_statusLabel->setText("");
        return;
    }
    
    LrcParser parser;
    if (parser.parse(text)) {
        int lineCount = parser.lineCount();
        QString status = QString("已识别 %1 行歌词").arg(lineCount);
        
        if (!parser.title().isEmpty()) {
            status += QString(" | 标题: %1").arg(parser.title());
        }
        if (!parser.artist().isEmpty()) {
            status += QString(" | 艺术家: %1").arg(parser.artist());
        }
        
        m_statusLabel->setText(status);
        m_statusLabel->setStyleSheet("color: #27ae60; font-size: 11px;");
    } else {
        m_statusLabel->setText("未识别到有效的LRC时间标签");
        m_statusLabel->setStyleSheet("color: #e67e22; font-size: 11px;");
    }
}

bool AddLyricsDialog::validateInput()
{
    if (content().isEmpty()) {
        showError("请输入歌词内容");
        m_contentEdit->setFocus();
        return false;
    }
    
    // Check for at least one time tag
    if (!LrcParser::isValidLrc(content())) {
        showError("歌词格式无效，请确保包含正确的时间标签 [mm:ss.xx]");
        return false;
    }
    
    return true;
}

void AddLyricsDialog::updatePreview()
{
    // Called when content changes to update preview
}

void AddLyricsDialog::insertTimestamp()
{
    // Insert a timestamp template at cursor position
    QTextCursor cursor = m_contentEdit->textCursor();
    cursor.insertText("[00:00.00]");
    m_contentEdit->setFocus();
}
