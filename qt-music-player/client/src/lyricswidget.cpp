/**
 * LyricsWidget Implementation
 * Widget for displaying synchronized lyrics
 */

#include "lyricswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>

LyricsWidget::LyricsWidget(QWidget *parent)
    : QWidget(parent)
    , m_currentIndex(-1)
    , m_currentPosition(0)
    , m_duration(0)
    , m_offset(0)
    , m_fontSize(16)
    , m_highlightColor(QColor("#3498db"))
    , m_normalColor(QColor("#cccccc"))
    , m_backgroundColor(QColor("#2a2a2a"))
    , m_scrollOffset(0)
    , m_targetScrollOffset(0)
    , m_animationEnabled(true)
    , m_scrollAnimation(new QPropertyAnimation(this, "scrollOffset", this))
    , m_lineSpacing(15)
    , m_padding(20)
{
    setMinimumSize(200, 100);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // Configure scroll animation
    m_scrollAnimation->setDuration(300);
    m_scrollAnimation->setEasingCurve(QEasingCurve::OutCubic);
    
    connect(m_scrollAnimation, &QPropertyAnimation::finished,
            this, &LyricsWidget::onScrollAnimationFinished);
}

LyricsWidget::~LyricsWidget()
{
}

void LyricsWidget::setLyrics(const QString& lrcContent)
{
    m_parser.parse(lrcContent);
    m_lyrics = m_parser.lyrics();
    m_currentIndex = -1;
    m_scrollOffset = 0;
    updateLayout();
    update();
    emit lyricsLoaded();
}

void LyricsWidget::setLyrics(const LrcParser& parser)
{
    m_lyrics = parser.lyrics();
    m_offset = parser.offset();
    m_currentIndex = -1;
    m_scrollOffset = 0;
    updateLayout();
    update();
    emit lyricsLoaded();
}

void LyricsWidget::clear()
{
    m_lyrics.clear();
    m_lineRects.clear();
    m_currentIndex = -1;
    m_scrollOffset = 0;
    m_scrollAnimation->stop();
    update();
    emit lyricsCleared();
}

bool LyricsWidget::hasLyrics() const
{
    return !m_lyrics.isEmpty();
}

void LyricsWidget::setPosition(qint64 positionMs)
{
    m_currentPosition = positionMs;
    
    int newIndex = -1;
    qint64 adjustedPosition = positionMs + m_offset;
    
    // Find current line
    for (int i = m_lyrics.count() - 1; i >= 0; i--) {
        if (m_lyrics[i].time <= adjustedPosition) {
            newIndex = i;
            break;
        }
    }
    
    if (newIndex != m_currentIndex) {
        m_currentIndex = newIndex;
        if (m_animationEnabled && newIndex >= 0) {
            scrollToLine(newIndex);
        }
        update();
    }
}

void LyricsWidget::setDuration(qint64 durationMs)
{
    m_duration = durationMs;
}

int LyricsWidget::offset() const
{
    return m_offset;
}

void LyricsWidget::setOffset(int offsetMs)
{
    m_offset = offsetMs;
    emit offsetChanged(m_offset);
    setPosition(m_currentPosition);  // Recalculate current line
}

void LyricsWidget::adjustOffset(int deltaMs)
{
    setOffset(m_offset + deltaMs);
}

void LyricsWidget::setFontSize(int size)
{
    m_fontSize = qBound(10, size, 32);
    updateLayout();
    update();
}

int LyricsWidget::fontSize() const
{
    return m_fontSize;
}

void LyricsWidget::setHighlightColor(const QColor& color)
{
    m_highlightColor = color;
    update();
}

void LyricsWidget::setNormalColor(const QColor& color)
{
    m_normalColor = color;
    update();
}

void LyricsWidget::setBackgroundColor(const QColor& color)
{
    m_backgroundColor = color;
    update();
}

int LyricsWidget::scrollOffset() const
{
    return m_scrollOffset;
}

void LyricsWidget::setScrollOffset(int offset)
{
    m_scrollOffset = offset;
    update();
}

void LyricsWidget::setAnimationEnabled(bool enabled)
{
    m_animationEnabled = enabled;
}

bool LyricsWidget::isAnimationEnabled() const
{
    return m_animationEnabled;
}

int LyricsWidget::currentLineIndex() const
{
    return m_currentIndex;
}

QString LyricsWidget::currentLineText() const
{
    if (m_currentIndex >= 0 && m_currentIndex < m_lyrics.count()) {
        return m_lyrics[m_currentIndex].text;
    }
    return QString();
}

void LyricsWidget::scrollToLine(int index)
{
    if (index < 0 || index >= m_lineRects.count()) {
        return;
    }
    
    int targetY = m_lineRects[index].center().y() - height() / 2;
    animateScrollTo(targetY);
}

void LyricsWidget::scrollToCurrentLine()
{
    scrollToLine(m_currentIndex);
}

void LyricsWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::TextAntialiasing);
    
    // Background
    painter.fillRect(rect(), m_backgroundColor);
    
    if (m_lyrics.isEmpty()) {
        // Draw placeholder
        painter.setPen(m_normalColor);
        QFont font = painter.font();
        font.setPointSize(m_fontSize);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, "暂无歌词");
        return;
    }
    
    // Translate for scrolling
    painter.translate(0, -m_scrollOffset);
    
    // Draw lyrics
    QFont normalFont = painter.font();
    normalFont.setPointSize(m_fontSize);
    
    QFont highlightFont = normalFont;
    highlightFont.setBold(true);
    highlightFont.setPointSize(m_fontSize + 2);
    
    for (int i = 0; i < m_lyrics.count(); i++) {
        QRect lineRect = lineRect(i);
        
        // Skip if not visible
        int visibleTop = m_scrollOffset - lineHeight();
        int visibleBottom = m_scrollOffset + height() + lineHeight();
        
        if (lineRect.bottom() < visibleTop || lineRect.top() > visibleBottom) {
            continue;
        }
        
        bool isCurrent = (i == m_currentIndex);
        
        if (isCurrent) {
            painter.setPen(m_highlightColor);
            painter.setFont(highlightFont);
        } else {
            // Fade based on distance from current
            int distance = qAbs(i - m_currentIndex);
            int alpha = qMax(80, 255 - distance * 40);
            QColor color = m_normalColor;
            color.setAlpha(alpha);
            painter.setPen(color);
            painter.setFont(normalFont);
        }
        
        painter.drawText(lineRect, Qt::AlignCenter, m_lyrics[i].text);
    }
}

void LyricsWidget::resizeEvent(QResizeEvent* event)
{
    Q_UNUSED(event);
    updateLayout();
}

void LyricsWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        int index = lineAtPosition(event->position().y() + m_scrollOffset);
        if (index >= 0 && index < m_lyrics.count()) {
            emit lineClicked(index, m_lyrics[index].time);
        }
    }
    QWidget::mousePressEvent(event);
}

void LyricsWidget::wheelEvent(QWheelEvent* event)
{
    int delta = event->angleDelta().y();
    int scroll = delta > 0 ? -30 : 30;
    
    m_scrollOffset = qBound(0, m_scrollOffset + scroll, 
                            qMax(0, m_lineRects.last().bottom() - height() + m_padding));
    update();
    
    event->accept();
}

void LyricsWidget::onScrollAnimationFinished()
{
    // Animation completed
}

void LyricsWidget::updateLayout()
{
    m_lineRects.clear();
    
    if (m_lyrics.isEmpty()) {
        return;
    }
    
    QFont font;
    font.setPointSize(m_fontSize);
    QFontMetrics fm(font);
    
    int y = height() / 2;  // Start from center
    int lh = lineHeight();
    
    for (int i = 0; i < m_lyrics.count(); i++) {
        QRect rect(m_padding, y, width() - 2 * m_padding, lh);
        m_lineRects.append(rect);
        y += lh + m_lineSpacing;
    }
}

void LyricsWidget::animateScrollTo(int targetOffset)
{
    targetOffset = qBound(0, targetOffset, 
                          qMax(0, m_lineRects.isEmpty() ? 0 : 
                               m_lineRects.last().bottom() - height() + m_padding));
    
    if (m_animationEnabled) {
        m_scrollAnimation->stop();
        m_scrollAnimation->setStartValue(m_scrollOffset);
        m_scrollAnimation->setEndValue(targetOffset);
        m_scrollAnimation->start();
    } else {
        m_scrollOffset = targetOffset;
        update();
    }
}

int LyricsWidget::lineHeight() const
{
    return m_fontSize * 2;
}

int LyricsWidget::lineAtPosition(int y) const
{
    for (int i = 0; i < m_lineRects.count(); i++) {
        if (m_lineRects[i].contains(width() / 2, y)) {
            return i;
        }
    }
    return -1;
}

QRect LyricsWidget::lineRect(int index) const
{
    if (index >= 0 && index < m_lineRects.count()) {
        return m_lineRects[index];
    }
    return QRect();
}
