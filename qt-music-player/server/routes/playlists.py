"""
Playlists Routes - Playlist Management API
"""
from flask import request, jsonify
from flask_jwt_extended import jwt_required, get_jwt_identity

from . import playlists_bp
from models import db, Playlist, PlaylistSong, Song


@playlists_bp.route('', methods=['GET'])
@jwt_required()
def get_playlists():
    """Get all playlists for current user"""
    current_user_id = get_jwt_identity()
    
    playlists = Playlist.query.filter_by(user_id=current_user_id)\
        .order_by(Playlist.created_at.desc()).all()
    
    return jsonify({
        'playlists': [p.to_dict() for p in playlists]
    }), 200


@playlists_bp.route('/<int:playlist_id>', methods=['GET'])
@jwt_required()
def get_playlist(playlist_id):
    """Get single playlist with songs"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    # Get songs in playlist
    playlist_songs = PlaylistSong.query.filter_by(playlist_id=playlist_id)\
        .order_by(PlaylistSong.position).all()
    
    songs = [ps.song.to_dict() for ps in playlist_songs if ps.song]
    
    result = playlist.to_dict()
    result['songs'] = songs
    
    return jsonify({'playlist': result}), 200


@playlists_bp.route('', methods=['POST'])
@jwt_required()
def create_playlist():
    """Create a new playlist"""
    current_user_id = get_jwt_identity()
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    name = data.get('name', '').strip()
    
    if not name:
        return jsonify({'error': '播放列表名称不能为空'}), 400
    
    try:
        playlist = Playlist(
            user_id=current_user_id,
            name=name,
            description=data.get('description', '').strip() or None,
            cover_url=data.get('cover_url', '').strip() or None,
            is_public=data.get('is_public', False)
        )
        
        db.session.add(playlist)
        db.session.commit()
        
        return jsonify({
            'message': '播放列表创建成功',
            'playlist': playlist.to_dict()
        }), 201
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'创建失败: {str(e)}'}), 500


@playlists_bp.route('/<int:playlist_id>', methods=['PUT'])
@jwt_required()
def update_playlist(playlist_id):
    """Update playlist details"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    try:
        if 'name' in data:
            name = data['name'].strip()
            if not name:
                return jsonify({'error': '播放列表名称不能为空'}), 400
            playlist.name = name
        
        if 'description' in data:
            playlist.description = data['description'].strip() or None
        
        if 'cover_url' in data:
            playlist.cover_url = data['cover_url'].strip() or None
        
        if 'is_public' in data:
            playlist.is_public = data['is_public']
        
        db.session.commit()
        
        return jsonify({
            'message': '更新成功',
            'playlist': playlist.to_dict()
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@playlists_bp.route('/<int:playlist_id>', methods=['DELETE'])
@jwt_required()
def delete_playlist(playlist_id):
    """Delete a playlist"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    try:
        db.session.delete(playlist)
        db.session.commit()
        
        return jsonify({'message': '删除成功'}), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'删除失败: {str(e)}'}), 500


@playlists_bp.route('/<int:playlist_id>/songs', methods=['POST'])
@jwt_required()
def add_song_to_playlist(playlist_id):
    """Add a song to playlist"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    song_id = data.get('song_id')
    
    if not song_id:
        return jsonify({'error': '请提供歌曲ID'}), 400
    
    # Verify song belongs to user
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    # Check if already in playlist
    existing = PlaylistSong.query.filter_by(
        playlist_id=playlist_id, 
        song_id=song_id
    ).first()
    
    if existing:
        return jsonify({'error': '歌曲已在播放列表中'}), 409
    
    try:
        # Get next position
        max_position = db.session.query(db.func.max(PlaylistSong.position))\
            .filter_by(playlist_id=playlist_id).scalar() or 0
        
        playlist_song = PlaylistSong(
            playlist_id=playlist_id,
            song_id=song_id,
            position=max_position + 1
        )
        
        db.session.add(playlist_song)
        db.session.commit()
        
        return jsonify({
            'message': '歌曲已添加到播放列表',
            'position': playlist_song.position
        }), 201
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'添加失败: {str(e)}'}), 500


@playlists_bp.route('/<int:playlist_id>/songs/<int:song_id>', methods=['DELETE'])
@jwt_required()
def remove_song_from_playlist(playlist_id, song_id):
    """Remove a song from playlist"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    playlist_song = PlaylistSong.query.filter_by(
        playlist_id=playlist_id,
        song_id=song_id
    ).first()
    
    if not playlist_song:
        return jsonify({'error': '歌曲不在播放列表中'}), 404
    
    try:
        db.session.delete(playlist_song)
        db.session.commit()
        
        return jsonify({'message': '歌曲已从播放列表移除'}), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'移除失败: {str(e)}'}), 500


@playlists_bp.route('/<int:playlist_id>/songs/reorder', methods=['PUT'])
@jwt_required()
def reorder_playlist_songs(playlist_id):
    """Reorder songs in playlist"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    data = request.get_json()
    
    if not data or 'song_ids' not in data:
        return jsonify({'error': '请提供歌曲顺序'}), 400
    
    song_ids = data['song_ids']
    
    if not isinstance(song_ids, list):
        return jsonify({'error': 'song_ids必须是数组'}), 400
    
    try:
        for position, song_id in enumerate(song_ids, start=1):
            playlist_song = PlaylistSong.query.filter_by(
                playlist_id=playlist_id,
                song_id=song_id
            ).first()
            
            if playlist_song:
                playlist_song.position = position
        
        db.session.commit()
        
        return jsonify({'message': '顺序更新成功'}), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@playlists_bp.route('/export/<int:playlist_id>', methods=['GET'])
@jwt_required()
def export_playlist(playlist_id):
    """Export playlist as JSON"""
    current_user_id = get_jwt_identity()
    
    playlist = Playlist.query.filter_by(id=playlist_id, user_id=current_user_id).first()
    
    if not playlist:
        return jsonify({'error': '播放列表不存在'}), 404
    
    playlist_songs = PlaylistSong.query.filter_by(playlist_id=playlist_id)\
        .order_by(PlaylistSong.position).all()
    
    songs = []
    for ps in playlist_songs:
        if ps.song:
            songs.append({
                'title': ps.song.title,
                'artist': ps.song.artist,
                'album': ps.song.album,
                'duration': ps.song.duration,
                'file_path': ps.song.file_path
            })
    
    export_data = {
        'name': playlist.name,
        'description': playlist.description,
        'songs': songs,
        'exported_at': datetime.utcnow().isoformat()
    }
    
    return jsonify(export_data), 200


@playlists_bp.route('/import', methods=['POST'])
@jwt_required()
def import_playlist():
    """Import playlist from JSON"""
    current_user_id = get_jwt_identity()
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    name = data.get('name', '').strip()
    
    if not name:
        return jsonify({'error': '播放列表名称不能为空'}), 400
    
    songs_data = data.get('songs', [])
    
    try:
        # Create playlist
        playlist = Playlist(
            user_id=current_user_id,
            name=name,
            description=data.get('description', '').strip() or None
        )
        
        db.session.add(playlist)
        db.session.flush()
        
        # Add songs if they exist in user's library
        added_count = 0
        for position, song_data in enumerate(songs_data, start=1):
            # Try to find song by file_path or title+artist
            song = None
            
            if song_data.get('file_path'):
                song = Song.query.filter_by(
                    user_id=current_user_id,
                    file_path=song_data['file_path']
                ).first()
            
            if not song and song_data.get('title'):
                query = Song.query.filter_by(
                    user_id=current_user_id,
                    title=song_data['title']
                )
                if song_data.get('artist'):
                    query = query.filter_by(artist=song_data['artist'])
                song = query.first()
            
            if song:
                playlist_song = PlaylistSong(
                    playlist_id=playlist.id,
                    song_id=song.id,
                    position=position
                )
                db.session.add(playlist_song)
                added_count += 1
        
        db.session.commit()
        
        return jsonify({
            'message': f'导入成功，添加了{added_count}首歌曲',
            'playlist': playlist.to_dict()
        }), 201
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'导入失败: {str(e)}'}), 500


# Import datetime at the top
from datetime import datetime
