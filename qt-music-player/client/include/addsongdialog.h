#ifndef ADDSONGDIALOG_H
#define ADDSONGDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QLabel>

namespace Ui {
class AddSongDialog;
}

/**
 * @brief AddSongDialog - Dialog for adding a new song
 */
class AddSongDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddSongDialog(QWidget *parent = nullptr);
    ~AddSongDialog();
    
    // Song data
    QString title() const;
    QString artist() const;
    QString album() const;
    QString filePath() const;
    int duration() const;
    
    // Set initial values (for editing)
    void setTitle(const QString& title);
    void setArtist(const QString& artist);
    void setAlbum(const QString& album);
    void setFilePath(const QString& path);
    void setDuration(int seconds);
    
    // Mode
    void setEditMode(bool edit);
    bool isEditMode() const;
    
    // UI state
    void setLoading(bool loading);
    void showError(const QString& message);

signals:
    void songDataReady(const QString& title, const QString& artist, 
                       const QString& album, const QString& filePath, int duration);

private slots:
    void onBrowseClicked();
    void onOkClicked();
    void onFileSelected(const QString& path);
    void parseAudioMetadata(const QString& filePath);

private:
    void setupUI();
    void connectSignals();
    bool validateInput();
    QString formatDuration(int seconds) const;

private:
    Ui::AddSongDialog *ui;
    
    // UI elements
    QLineEdit* m_titleEdit;
    QLineEdit* m_artistEdit;
    QLineEdit* m_albumEdit;
    QLineEdit* m_filePathEdit;
    QPushButton* m_browseButton;
    QSpinBox* m_durationMinutes;
    QSpinBox* m_durationSeconds;
    QPushButton* m_okButton;
    QPushButton* m_cancelButton;
    QLabel* m_errorLabel;
    
    bool m_isEditMode;
    bool m_isLoading;
};

#endif // ADDSONGDIALOG_H
