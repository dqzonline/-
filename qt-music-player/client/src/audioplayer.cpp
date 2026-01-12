/**
 * AudioPlayer Implementation
 * Core audio playback engine using QMediaPlayer
 */

#include "audioplayer.h"

AudioPlayer::AudioPlayer(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_audioOutput(new QAudioOutput(this))
    , m_progressTimer(new QTimer(this))
    , m_playMode(PlayMode::Sequential)
    , m_lastVolume(80)
    , m_lastDuration(0)
{
    // Setup media player
    m_player->setAudioOutput(m_audioOutput);
    m_audioOutput->setVolume(0.8f);  // Default 80%
    
    // Connect signals
    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &AudioPlayer::onMediaStatusChanged);
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &AudioPlayer::onPlaybackStateChanged);
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &AudioPlayer::onPositionChanged);
    connect(m_player, &QMediaPlayer::durationChanged,
            this, &AudioPlayer::onDurationChanged);
    connect(m_player, &QMediaPlayer::errorOccurred,
            this, &AudioPlayer::onErrorOccurred);
    
    // Progress timer for smooth updates
    m_progressTimer->setInterval(100);  // 100ms
    connect(m_progressTimer, &QTimer::timeout,
            this, &AudioPlayer::onUpdateProgress);
}

AudioPlayer::~AudioPlayer()
{
    stop();
}

// === Playback Control ===

void AudioPlayer::play()
{
    m_player->play();
    m_progressTimer->start();
}

void AudioPlayer::pause()
{
    m_player->pause();
    m_progressTimer->stop();
}

void AudioPlayer::stop()
{
    m_player->stop();
    m_progressTimer->stop();
}

void AudioPlayer::togglePlayPause()
{
    if (isPlaying()) {
        pause();
    } else {
        play();
    }
}

// === Track Loading ===

void AudioPlayer::setSource(const QString& filePath)
{
    m_currentSource = filePath;
    m_player->setSource(QUrl::fromLocalFile(filePath));
    emit sourceChanged(filePath);
}

void AudioPlayer::setSource(const QUrl& url)
{
    m_currentSource = url.toString();
    m_player->setSource(url);
    emit sourceChanged(m_currentSource);
}

QString AudioPlayer::currentSource() const
{
    return m_currentSource;
}

// === Position Control ===

qint64 AudioPlayer::position() const
{
    return m_player->position();
}

qint64 AudioPlayer::duration() const
{
    return m_player->duration();
}

void AudioPlayer::setPosition(qint64 position)
{
    m_player->setPosition(position);
}

void AudioPlayer::seek(qint64 offset)
{
    qint64 newPos = position() + offset;
    newPos = qBound(qint64(0), newPos, duration());
    setPosition(newPos);
}

void AudioPlayer::seekForward(int seconds)
{
    seek(seconds * 1000);
}

void AudioPlayer::seekBackward(int seconds)
{
    seek(-seconds * 1000);
}

// === Volume Control ===

int AudioPlayer::volume() const
{
    return static_cast<int>(m_audioOutput->volume() * 100);
}

void AudioPlayer::setVolume(int volume)
{
    volume = qBound(0, volume, 100);
    m_audioOutput->setVolume(volume / 100.0f);
    m_lastVolume = volume;
    emit volumeChanged(volume);
}

bool AudioPlayer::isMuted() const
{
    return m_audioOutput->isMuted();
}

void AudioPlayer::setMuted(bool muted)
{
    m_audioOutput->setMuted(muted);
    emit mutedChanged(muted);
}

void AudioPlayer::toggleMute()
{
    setMuted(!isMuted());
}

// === Play Mode ===

PlayMode AudioPlayer::playMode() const
{
    return m_playMode;
}

void AudioPlayer::setPlayMode(PlayMode mode)
{
    if (m_playMode != mode) {
        m_playMode = mode;
        emit playModeChanged(mode);
    }
}

QString AudioPlayer::playModeString() const
{
    switch (m_playMode) {
        case PlayMode::Sequential: return "sequential";
        case PlayMode::LoopAll: return "loop_all";
        case PlayMode::LoopOne: return "loop_one";
        case PlayMode::Shuffle: return "shuffle";
    }
    return "sequential";
}

PlayMode AudioPlayer::playModeFromString(const QString& mode)
{
    if (mode == "loop_all") return PlayMode::LoopAll;
    if (mode == "loop_one") return PlayMode::LoopOne;
    if (mode == "shuffle") return PlayMode::Shuffle;
    return PlayMode::Sequential;
}

// === State ===

QMediaPlayer::PlaybackState AudioPlayer::state() const
{
    return m_player->playbackState();
}

bool AudioPlayer::isPlaying() const
{
    return m_player->playbackState() == QMediaPlayer::PlayingState;
}

bool AudioPlayer::isPaused() const
{
    return m_player->playbackState() == QMediaPlayer::PausedState;
}

bool AudioPlayer::isStopped() const
{
    return m_player->playbackState() == QMediaPlayer::StoppedState;
}

QString AudioPlayer::errorString() const
{
    return m_player->errorString();
}

// === Private Slots ===

void AudioPlayer::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    switch (status) {
        case QMediaPlayer::LoadedMedia:
            emit mediaLoaded();
            break;
        case QMediaPlayer::EndOfMedia:
            m_progressTimer->stop();
            emit mediaEnded();
            
            // Handle loop mode
            if (m_playMode == PlayMode::LoopOne) {
                setPosition(0);
                play();
            }
            break;
        default:
            break;
    }
}

void AudioPlayer::onPlaybackStateChanged(QMediaPlayer::PlaybackState state)
{
    emit playbackStateChanged(state);
    
    switch (state) {
        case QMediaPlayer::PlayingState:
            emit playing();
            break;
        case QMediaPlayer::PausedState:
            emit paused();
            break;
        case QMediaPlayer::StoppedState:
            emit stopped();
            break;
    }
}

void AudioPlayer::onPositionChanged(qint64 position)
{
    emit positionChanged(position);
}

void AudioPlayer::onDurationChanged(qint64 duration)
{
    m_lastDuration = duration;
    emit durationChanged(duration);
}

void AudioPlayer::onErrorOccurred(QMediaPlayer::Error err, const QString& errorString)
{
    Q_UNUSED(err);
    emit error(errorString);
}

void AudioPlayer::onUpdateProgress()
{
    if (m_lastDuration > 0) {
        double progress = static_cast<double>(position()) / m_lastDuration;
        emit progressChanged(progress);
    }
}
