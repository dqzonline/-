#ifndef ADDLYRICSDIALOG_H
#define ADDLYRICSDIALOG_H

#include <QDialog>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QLabel>
#include <QComboBox>

namespace Ui {
class AddLyricsDialog;
}

/**
 * @brief AddLyricsDialog - Dialog for adding/editing LRC lyrics
 */
class AddLyricsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddLyricsDialog(QWidget *parent = nullptr);
    ~AddLyricsDialog();
    
    // Lyrics data
    QString content() const;
    int offset() const;
    QString language() const;
    
    // Set initial values
    void setContent(const QString& content);
    void setOffset(int offsetMs);
    void setLanguage(const QString& language);
    void setSongInfo(const QString& title, const QString& artist);
    
    // Mode
    void setEditMode(bool edit);
    bool isEditMode() const;
    
    // UI state
    void setLoading(bool loading);
    void showError(const QString& message);
    void showSuccess(const QString& message);

signals:
    void lyricsReady(const QString& content, int offset, const QString& language);

private slots:
    void onImportClicked();
    void onPreviewClicked();
    void onOkClicked();
    void onContentChanged();
    void validateLrcFormat();

private:
    void setupUI();
    void connectSignals();
    bool validateInput();
    void updatePreview();
    void insertTimestamp();

private:
    Ui::AddLyricsDialog *ui;
    
    // UI elements
    QPlainTextEdit* m_contentEdit;
    QSpinBox* m_offsetSpin;
    QComboBox* m_languageCombo;
    QPushButton* m_importButton;
    QPushButton* m_previewButton;
    QPushButton* m_insertTimeButton;
    QPushButton* m_okButton;
    QPushButton* m_cancelButton;
    QLabel* m_songInfoLabel;
    QLabel* m_errorLabel;
    QLabel* m_statusLabel;
    
    QString m_songTitle;
    QString m_songArtist;
    bool m_isEditMode;
    bool m_isLoading;
};

#endif // ADDLYRICSDIALOG_H
