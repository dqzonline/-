#ifndef PLAYLISTDIALOG_H
#define PLAYLISTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>

namespace Ui {
class PlaylistDialog;
}

/**
 * @brief PlaylistDialog - Dialog for creating/editing playlists
 */
class PlaylistDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PlaylistDialog(QWidget *parent = nullptr);
    ~PlaylistDialog();
    
    // Playlist data
    QString name() const;
    QString description() const;
    bool isPublic() const;
    
    // Set initial values
    void setName(const QString& name);
    void setDescription(const QString& description);
    void setPublic(bool isPublic);
    
    // Mode
    void setEditMode(bool edit);
    bool isEditMode() const;
    
    // UI state
    void setLoading(bool loading);
    void showError(const QString& message);

signals:
    void playlistReady(const QString& name, const QString& description, bool isPublic);

private slots:
    void onOkClicked();
    void onInputChanged();

private:
    void setupUI();
    void connectSignals();
    bool validateInput();

private:
    Ui::PlaylistDialog *ui;
    
    // UI elements
    QLineEdit* m_nameEdit;
    QPlainTextEdit* m_descriptionEdit;
    QCheckBox* m_publicCheck;
    QPushButton* m_okButton;
    QPushButton* m_cancelButton;
    QLabel* m_errorLabel;
    
    bool m_isEditMode;
    bool m_isLoading;
};

#endif // PLAYLISTDIALOG_H
