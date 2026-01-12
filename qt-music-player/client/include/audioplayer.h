#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>

/**
 * @brief PlayMode - Defines different playback modes
 */
enum class PlayMode {
    Sequential,  // 顺序播放
    LoopAll,     // 列表循环
    LoopOne,     // 单曲循环
    Shuffle      // 随机播放
};

/**
 * @brief AudioPlayer - Core audio playback engine
 * Wraps QMediaPlayer with extended functionality
 */
class AudioPlayer : public QObject
{
    Q_OBJECT

public:
    explicit AudioPlayer(QObject *parent = nullptr);
    ~AudioPlayer();
    
    // Playback control
    void play();
    void pause();
    void stop();
    void togglePlayPause();
    
    // Track loading
    void setSource(const QString& filePath);
    void setSource(const QUrl& url);
    QString currentSource() const;
    
    // Position control
    qint64 position() const;
    qint64 duration() const;
    void setPosition(qint64 position);
    void seek(qint64 offset);  // Relative seek
    void seekForward(int seconds = 5);
    void seekBackward(int seconds = 5);
    
    // Volume control
    int volume() const;
    void setVolume(int volume);  // 0-100
    bool isMuted() const;
    void setMuted(bool muted);
    void toggleMute();
    
    // Play mode
    PlayMode playMode() const;
    void setPlayMode(PlayMode mode);
    QString playModeString() const;
    static PlayMode playModeFromString(const QString& mode);
    
    // State
    QMediaPlayer::PlaybackState state() const;
    bool isPlaying() const;
    bool isPaused() const;
    bool isStopped() const;
    
    // Error handling
    QString errorString() const;

signals:
    // State signals
    void playbackStateChanged(QMediaPlayer::PlaybackState state);
    void playing();
    void paused();
    void stopped();
    
    // Progress signals
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void progressChanged(double progress);  // 0.0 - 1.0
    
    // Volume signals
    void volumeChanged(int volume);
    void mutedChanged(bool muted);
    
    // Play mode signals
    void playModeChanged(PlayMode mode);
    
    // Track signals
    void sourceChanged(const QString& source);
    void mediaLoaded();
    void mediaEnded();
    
    // Error signals
    void error(const QString& errorString);

private slots:
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);
    void onPositionChanged(qint64 position);
    void onDurationChanged(qint64 duration);
    void onErrorOccurred(QMediaPlayer::Error error, const QString& errorString);
    void onUpdateProgress();

private:
    QMediaPlayer* m_player;
    QAudioOutput* m_audioOutput;
    QTimer* m_progressTimer;
    
    PlayMode m_playMode;
    QString m_currentSource;
    int m_lastVolume;  // For mute toggle
    qint64 m_lastDuration;
};

#endif // AUDIOPLAYER_H
