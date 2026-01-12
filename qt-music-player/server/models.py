"""
Qt Music Player Database Models
"""
from datetime import datetime
from flask_sqlalchemy import SQLAlchemy

db = SQLAlchemy()


class User(db.Model):
    """User model for authentication and profile"""
    __tablename__ = 'users'
    
    id = db.Column(db.Integer, primary_key=True)
    username = db.Column(db.String(50), unique=True, nullable=False, index=True)
    password_hash = db.Column(db.String(255), nullable=False)
    email = db.Column(db.String(100), index=True)
    avatar_url = db.Column(db.String(500))
    created_at = db.Column(db.DateTime, default=datetime.utcnow)
    updated_at = db.Column(db.DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)
    last_login = db.Column(db.DateTime)
    is_active = db.Column(db.Boolean, default=True)
    
    # Relationships
    songs = db.relationship('Song', backref='user', lazy='dynamic', cascade='all, delete-orphan')
    playlists = db.relationship('Playlist', backref='user', lazy='dynamic', cascade='all, delete-orphan')
    settings = db.relationship('UserSettings', backref='user', uselist=False, cascade='all, delete-orphan')
    play_history = db.relationship('PlayHistory', backref='user', lazy='dynamic', cascade='all, delete-orphan')
    
    def to_dict(self):
        return {
            'id': self.id,
            'username': self.username,
            'email': self.email,
            'avatar_url': self.avatar_url,
            'created_at': self.created_at.isoformat() if self.created_at else None,
            'last_login': self.last_login.isoformat() if self.last_login else None
        }


class Song(db.Model):
    """Song model for music files"""
    __tablename__ = 'songs'
    
    id = db.Column(db.Integer, primary_key=True)
    user_id = db.Column(db.Integer, db.ForeignKey('users.id'), nullable=False, index=True)
    title = db.Column(db.String(200), nullable=False, index=True)
    artist = db.Column(db.String(200), index=True)
    album = db.Column(db.String(200), index=True)
    duration = db.Column(db.Integer, default=0)
    file_path = db.Column(db.String(500), nullable=False)
    file_name = db.Column(db.String(255), nullable=False)
    file_size = db.Column(db.BigInteger, default=0)
    format = db.Column(db.String(20))
    bitrate = db.Column(db.Integer)
    sample_rate = db.Column(db.Integer)
    cover_url = db.Column(db.String(500))
    play_count = db.Column(db.Integer, default=0)
    last_played = db.Column(db.DateTime)
    created_at = db.Column(db.DateTime, default=datetime.utcnow)
    updated_at = db.Column(db.DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)
    
    # Relationships
    lyrics = db.relationship('Lyrics', backref='song', uselist=False, cascade='all, delete-orphan')
    
    def to_dict(self):
        return {
            'id': self.id,
            'user_id': self.user_id,
            'title': self.title,
            'artist': self.artist,
            'album': self.album,
            'duration': self.duration,
            'file_path': self.file_path,
            'file_name': self.file_name,
            'file_size': self.file_size,
            'format': self.format,
            'bitrate': self.bitrate,
            'sample_rate': self.sample_rate,
            'cover_url': self.cover_url,
            'play_count': self.play_count,
            'last_played': self.last_played.isoformat() if self.last_played else None,
            'created_at': self.created_at.isoformat() if self.created_at else None,
            'has_lyrics': self.lyrics is not None
        }


class Lyrics(db.Model):
    """Lyrics model for LRC format lyrics"""
    __tablename__ = 'lyrics'
    
    id = db.Column(db.Integer, primary_key=True)
    song_id = db.Column(db.Integer, db.ForeignKey('songs.id'), nullable=False, unique=True)
    content = db.Column(db.Text, nullable=False)
    offset = db.Column(db.Integer, default=0)  # milliseconds
    language = db.Column(db.String(20))
    created_at = db.Column(db.DateTime, default=datetime.utcnow)
    updated_at = db.Column(db.DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)
    
    def to_dict(self):
        return {
            'id': self.id,
            'song_id': self.song_id,
            'content': self.content,
            'offset': self.offset,
            'language': self.language,
            'created_at': self.created_at.isoformat() if self.created_at else None
        }


class Playlist(db.Model):
    """Playlist model"""
    __tablename__ = 'playlists'
    
    id = db.Column(db.Integer, primary_key=True)
    user_id = db.Column(db.Integer, db.ForeignKey('users.id'), nullable=False, index=True)
    name = db.Column(db.String(100), nullable=False)
    description = db.Column(db.Text)
    cover_url = db.Column(db.String(500))
    is_public = db.Column(db.Boolean, default=False)
    created_at = db.Column(db.DateTime, default=datetime.utcnow)
    updated_at = db.Column(db.DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)
    
    # Relationships
    playlist_songs = db.relationship('PlaylistSong', backref='playlist', lazy='dynamic', cascade='all, delete-orphan')
    
    def to_dict(self):
        return {
            'id': self.id,
            'user_id': self.user_id,
            'name': self.name,
            'description': self.description,
            'cover_url': self.cover_url,
            'is_public': self.is_public,
            'song_count': self.playlist_songs.count(),
            'created_at': self.created_at.isoformat() if self.created_at else None
        }


class PlaylistSong(db.Model):
    """Association table for playlist and songs"""
    __tablename__ = 'playlist_songs'
    
    id = db.Column(db.Integer, primary_key=True)
    playlist_id = db.Column(db.Integer, db.ForeignKey('playlists.id'), nullable=False, index=True)
    song_id = db.Column(db.Integer, db.ForeignKey('songs.id'), nullable=False)
    position = db.Column(db.Integer, default=0)
    added_at = db.Column(db.DateTime, default=datetime.utcnow)
    
    # Relationships
    song = db.relationship('Song')
    
    __table_args__ = (
        db.UniqueConstraint('playlist_id', 'song_id', name='unique_playlist_song'),
    )


class UserSettings(db.Model):
    """User settings model"""
    __tablename__ = 'user_settings'
    
    id = db.Column(db.Integer, primary_key=True)
    user_id = db.Column(db.Integer, db.ForeignKey('users.id'), nullable=False, unique=True)
    play_mode = db.Column(db.Enum('sequential', 'loop_all', 'loop_one', 'shuffle'), default='sequential')
    volume = db.Column(db.Integer, default=80)
    last_song_id = db.Column(db.Integer, db.ForeignKey('songs.id', ondelete='SET NULL'))
    last_position = db.Column(db.Integer, default=0)
    theme = db.Column(db.String(50), default='default')
    show_lyrics = db.Column(db.Boolean, default=True)
    lyrics_offset = db.Column(db.Integer, default=0)
    created_at = db.Column(db.DateTime, default=datetime.utcnow)
    updated_at = db.Column(db.DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)
    
    # Relationships
    last_song = db.relationship('Song', foreign_keys=[last_song_id])
    
    def to_dict(self):
        return {
            'id': self.id,
            'user_id': self.user_id,
            'play_mode': self.play_mode,
            'volume': self.volume,
            'last_song_id': self.last_song_id,
            'last_position': self.last_position,
            'theme': self.theme,
            'show_lyrics': self.show_lyrics,
            'lyrics_offset': self.lyrics_offset
        }


class PlayHistory(db.Model):
    """Play history model"""
    __tablename__ = 'play_history'
    
    id = db.Column(db.Integer, primary_key=True)
    user_id = db.Column(db.Integer, db.ForeignKey('users.id'), nullable=False, index=True)
    song_id = db.Column(db.Integer, db.ForeignKey('songs.id'), nullable=False)
    played_at = db.Column(db.DateTime, default=datetime.utcnow, index=True)
    play_duration = db.Column(db.Integer, default=0)
    
    # Relationships
    song = db.relationship('Song')
    
    def to_dict(self):
        return {
            'id': self.id,
            'song_id': self.song_id,
            'song': self.song.to_dict() if self.song else None,
            'played_at': self.played_at.isoformat() if self.played_at else None,
            'play_duration': self.play_duration
        }
