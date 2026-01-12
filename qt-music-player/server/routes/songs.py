"""
Songs Routes - Music Management API
"""
import os
import uuid
from datetime import datetime
from flask import request, jsonify, current_app, send_file
from flask_jwt_extended import jwt_required, get_jwt_identity
from werkzeug.utils import secure_filename

from . import songs_bp
from models import db, Song, Lyrics, PlayHistory


def allowed_audio_file(filename):
    """Check if file is allowed audio format"""
    return '.' in filename and \
           filename.rsplit('.', 1)[1].lower() in current_app.config.get('ALLOWED_AUDIO_EXTENSIONS', set())


@songs_bp.route('', methods=['GET'])
@jwt_required()
def get_songs():
    """Get all songs for current user"""
    current_user_id = get_jwt_identity()
    
    # Query parameters
    page = request.args.get('page', 1, type=int)
    per_page = request.args.get('per_page', 50, type=int)
    search = request.args.get('search', '').strip()
    sort_by = request.args.get('sort_by', 'created_at')
    sort_order = request.args.get('sort_order', 'desc')
    
    # Limit per_page
    per_page = min(per_page, 100)
    
    # Build query
    query = Song.query.filter_by(user_id=current_user_id)
    
    # Search
    if search:
        search_filter = f'%{search}%'
        query = query.filter(
            db.or_(
                Song.title.ilike(search_filter),
                Song.artist.ilike(search_filter),
                Song.album.ilike(search_filter)
            )
        )
    
    # Sorting
    sort_column = getattr(Song, sort_by, Song.created_at)
    if sort_order == 'desc':
        query = query.order_by(sort_column.desc())
    else:
        query = query.order_by(sort_column.asc())
    
    # Pagination
    pagination = query.paginate(page=page, per_page=per_page, error_out=False)
    
    return jsonify({
        'songs': [song.to_dict() for song in pagination.items],
        'total': pagination.total,
        'pages': pagination.pages,
        'current_page': page,
        'per_page': per_page
    }), 200


@songs_bp.route('/<int:song_id>', methods=['GET'])
@jwt_required()
def get_song(song_id):
    """Get single song details"""
    current_user_id = get_jwt_identity()
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    return jsonify({'song': song.to_dict()}), 200


@songs_bp.route('', methods=['POST'])
@jwt_required()
def add_song():
    """Add a new song (metadata only)"""
    current_user_id = get_jwt_identity()
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    title = data.get('title', '').strip()
    file_path = data.get('file_path', '').strip()
    
    if not title:
        return jsonify({'error': '歌曲标题不能为空'}), 400
    
    if not file_path:
        return jsonify({'error': '文件路径不能为空'}), 400
    
    try:
        song = Song(
            user_id=current_user_id,
            title=title,
            artist=data.get('artist', '').strip() or None,
            album=data.get('album', '').strip() or None,
            duration=data.get('duration', 0),
            file_path=file_path,
            file_name=os.path.basename(file_path),
            file_size=data.get('file_size', 0),
            format=data.get('format', '').lower() or None,
            bitrate=data.get('bitrate'),
            sample_rate=data.get('sample_rate'),
            cover_url=data.get('cover_url', '').strip() or None
        )
        
        db.session.add(song)
        db.session.commit()
        
        return jsonify({
            'message': '歌曲添加成功',
            'song': song.to_dict()
        }), 201
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'添加失败: {str(e)}'}), 500


@songs_bp.route('/upload', methods=['POST'])
@jwt_required()
def upload_song():
    """Upload a music file"""
    current_user_id = get_jwt_identity()
    
    if 'file' not in request.files:
        return jsonify({'error': '没有选择文件'}), 400
    
    file = request.files['file']
    
    if file.filename == '':
        return jsonify({'error': '没有选择文件'}), 400
    
    if not allowed_audio_file(file.filename):
        return jsonify({'error': '不支持的音频格式'}), 400
    
    try:
        # Create user directory
        music_folder = current_app.config.get('MUSIC_FOLDER', '/var/music-player/uploads/music')
        user_folder = os.path.join(music_folder, str(current_user_id))
        os.makedirs(user_folder, exist_ok=True)
        
        # Generate unique filename
        original_filename = secure_filename(file.filename)
        file_ext = original_filename.rsplit('.', 1)[1].lower()
        unique_filename = f"{uuid.uuid4().hex}.{file_ext}"
        file_path = os.path.join(user_folder, unique_filename)
        
        # Save file
        file.save(file_path)
        file_size = os.path.getsize(file_path)
        
        # Get metadata from form
        title = request.form.get('title', original_filename.rsplit('.', 1)[0])
        artist = request.form.get('artist', '')
        album = request.form.get('album', '')
        duration = request.form.get('duration', 0, type=int)
        
        # Create song record
        song = Song(
            user_id=current_user_id,
            title=title,
            artist=artist or None,
            album=album or None,
            duration=duration,
            file_path=file_path,
            file_name=original_filename,
            file_size=file_size,
            format=file_ext
        )
        
        db.session.add(song)
        db.session.commit()
        
        return jsonify({
            'message': '上传成功',
            'song': song.to_dict()
        }), 201
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'上传失败: {str(e)}'}), 500


@songs_bp.route('/<int:song_id>', methods=['PUT'])
@jwt_required()
def update_song(song_id):
    """Update song metadata"""
    current_user_id = get_jwt_identity()
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    try:
        if 'title' in data:
            title = data['title'].strip()
            if not title:
                return jsonify({'error': '歌曲标题不能为空'}), 400
            song.title = title
        
        if 'artist' in data:
            song.artist = data['artist'].strip() or None
        
        if 'album' in data:
            song.album = data['album'].strip() or None
        
        if 'duration' in data:
            song.duration = data['duration']
        
        if 'cover_url' in data:
            song.cover_url = data['cover_url'].strip() or None
        
        if 'file_path' in data:
            song.file_path = data['file_path']
            song.file_name = os.path.basename(data['file_path'])
        
        db.session.commit()
        
        return jsonify({
            'message': '更新成功',
            'song': song.to_dict()
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@songs_bp.route('/<int:song_id>', methods=['DELETE'])
@jwt_required()
def delete_song(song_id):
    """Delete a song"""
    current_user_id = get_jwt_identity()
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    try:
        # Optionally delete file from disk
        # if os.path.exists(song.file_path):
        #     os.remove(song.file_path)
        
        db.session.delete(song)
        db.session.commit()
        
        return jsonify({'message': '删除成功'}), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'删除失败: {str(e)}'}), 500


@songs_bp.route('/<int:song_id>/play', methods=['POST'])
@jwt_required()
def record_play(song_id):
    """Record song play and increment play count"""
    current_user_id = get_jwt_identity()
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    try:
        # Update play count
        song.play_count += 1
        song.last_played = datetime.utcnow()
        
        # Record in play history
        data = request.get_json() or {}
        history = PlayHistory(
            user_id=current_user_id,
            song_id=song_id,
            play_duration=data.get('duration', 0)
        )
        db.session.add(history)
        db.session.commit()
        
        return jsonify({
            'message': '播放记录已更新',
            'play_count': song.play_count
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@songs_bp.route('/history', methods=['GET'])
@jwt_required()
def get_play_history():
    """Get user's play history"""
    current_user_id = get_jwt_identity()
    
    page = request.args.get('page', 1, type=int)
    per_page = request.args.get('per_page', 50, type=int)
    per_page = min(per_page, 100)
    
    query = PlayHistory.query.filter_by(user_id=current_user_id)\
        .order_by(PlayHistory.played_at.desc())
    
    pagination = query.paginate(page=page, per_page=per_page, error_out=False)
    
    return jsonify({
        'history': [h.to_dict() for h in pagination.items],
        'total': pagination.total,
        'pages': pagination.pages,
        'current_page': page
    }), 200


@songs_bp.route('/stream/<int:song_id>', methods=['GET'])
@jwt_required()
def stream_song(song_id):
    """Stream song file"""
    current_user_id = get_jwt_identity()
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    if not os.path.exists(song.file_path):
        return jsonify({'error': '音频文件不存在'}), 404
    
    return send_file(song.file_path, mimetype=f'audio/{song.format or "mpeg"}')
