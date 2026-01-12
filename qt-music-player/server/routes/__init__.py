"""
Qt Music Player API Routes
"""
from flask import Blueprint

# Create blueprints
auth_bp = Blueprint('auth', __name__, url_prefix='/api/auth')
songs_bp = Blueprint('songs', __name__, url_prefix='/api/songs')
lyrics_bp = Blueprint('lyrics', __name__, url_prefix='/api/lyrics')
playlists_bp = Blueprint('playlists', __name__, url_prefix='/api/playlists')
settings_bp = Blueprint('settings', __name__, url_prefix='/api/settings')

# Import routes after blueprint creation to avoid circular imports
from . import auth, songs, lyrics, playlists, settings
