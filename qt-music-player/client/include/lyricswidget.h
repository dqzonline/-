#ifndef LYRICSWIDGET_H
#define LYRICSWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QPropertyAnimation>

#include "lrcparser.h"

/**
 * @brief LyricsWidget - Widget for displaying synchronized lyrics
 * Features smooth scrolling and highlighting of current line
 */
class LyricsWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int scrollOffset READ scrollOffset WRITE setScrollOffset)

public:
    explicit LyricsWidget(QWidget *parent = nullptr);
    ~LyricsWidget();
    
    // Lyrics loading
    void setLyrics(const QString& lrcContent);
    void setLyrics(const LrcParser& parser);
    void clear();
    bool hasLyrics() const;
    
    // Synchronization
    void setPosition(qint64 positionMs);
    void setDuration(qint64 durationMs);
    
    // Offset adjustment
    int offset() const;
    void setOffset(int offsetMs);
    void adjustOffset(int deltaMs);
    
    // Appearance
    void setFontSize(int size);
    int fontSize() const;
    void setHighlightColor(const QColor& color);
    void setNormalColor(const QColor& color);
    void setBackgroundColor(const QColor& color);
    
    // Scroll animation
    int scrollOffset() const;
    void setScrollOffset(int offset);
    void setAnimationEnabled(bool enabled);
    bool isAnimationEnabled() const;
    
    // Current line
    int currentLineIndex() const;
    QString currentLineText() const;

signals:
    void lineClicked(int index, qint64 time);
    void offsetChanged(int offset);
    void lyricsLoaded();
    void lyricsCleared();

public slots:
    void scrollToLine(int index);
    void scrollToCurrentLine();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private slots:
    void onScrollAnimationFinished();

private:
    void updateLayout();
    void animateScrollTo(int targetOffset);
    int lineHeight() const;
    int lineAtPosition(int y) const;
    QRect lineRect(int index) const;

private:
    LrcParser m_parser;
    QList<LyricLine> m_lyrics;
    
    int m_currentIndex;
    qint64 m_currentPosition;
    qint64 m_duration;
    int m_offset;
    
    // Appearance
    int m_fontSize;
    QColor m_highlightColor;
    QColor m_normalColor;
    QColor m_backgroundColor;
    
    // Scrolling
    int m_scrollOffset;
    int m_targetScrollOffset;
    bool m_animationEnabled;
    QPropertyAnimation* m_scrollAnimation;
    
    // Layout
    int m_lineSpacing;
    int m_padding;
    QList<QRect> m_lineRects;
};

#endif // LYRICSWIDGET_H
