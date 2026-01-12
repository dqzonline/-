"""
Settings Routes - User Settings Management API
"""
from flask import request, jsonify
from flask_jwt_extended import jwt_required, get_jwt_identity

from . import settings_bp
from models import db, UserSettings, Song


@settings_bp.route('', methods=['GET'])
@jwt_required()
def get_settings():
    """Get current user settings"""
    current_user_id = get_jwt_identity()
    
    settings = UserSettings.query.filter_by(user_id=current_user_id).first()
    
    if not settings:
        # Create default settings if not exists
        settings = UserSettings(user_id=current_user_id)
        db.session.add(settings)
        db.session.commit()
    
    return jsonify({'settings': settings.to_dict()}), 200


@settings_bp.route('', methods=['PUT'])
@jwt_required()
def update_settings():
    """Update user settings"""
    current_user_id = get_jwt_identity()
    
    settings = UserSettings.query.filter_by(user_id=current_user_id).first()
    
    if not settings:
        settings = UserSettings(user_id=current_user_id)
        db.session.add(settings)
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    try:
        if 'play_mode' in data:
            if data['play_mode'] in ['sequential', 'loop_all', 'loop_one', 'shuffle']:
                settings.play_mode = data['play_mode']
            else:
                return jsonify({'error': '无效的播放模式'}), 400
        
        if 'volume' in data:
            volume = data['volume']
            if isinstance(volume, (int, float)) and 0 <= volume <= 100:
                settings.volume = int(volume)
            else:
                return jsonify({'error': '音量必须在0-100之间'}), 400
        
        if 'last_song_id' in data:
            song_id = data['last_song_id']
            if song_id is None:
                settings.last_song_id = None
            else:
                # Verify song exists and belongs to user
                song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
                if not song:
                    return jsonify({'error': '歌曲不存在'}), 404
                settings.last_song_id = song_id
        
        if 'last_position' in data:
            settings.last_position = data['last_position']
        
        if 'theme' in data:
            settings.theme = data['theme'].strip()
        
        if 'show_lyrics' in data:
            settings.show_lyrics = bool(data['show_lyrics'])
        
        if 'lyrics_offset' in data:
            settings.lyrics_offset = data['lyrics_offset']
        
        db.session.commit()
        
        return jsonify({
            'message': '设置更新成功',
            'settings': settings.to_dict()
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@settings_bp.route('/playback', methods=['PUT'])
@jwt_required()
def save_playback_state():
    """Save current playback state (called when app closes)"""
    current_user_id = get_jwt_identity()
    
    settings = UserSettings.query.filter_by(user_id=current_user_id).first()
    
    if not settings:
        settings = UserSettings(user_id=current_user_id)
        db.session.add(settings)
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    try:
        if 'song_id' in data:
            song_id = data['song_id']
            if song_id is not None:
                song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
                if song:
                    settings.last_song_id = song_id
        
        if 'position' in data:
            settings.last_position = data['position']
        
        if 'volume' in data:
            settings.volume = min(100, max(0, int(data['volume'])))
        
        if 'play_mode' in data:
            if data['play_mode'] in ['sequential', 'loop_all', 'loop_one', 'shuffle']:
                settings.play_mode = data['play_mode']
        
        db.session.commit()
        
        return jsonify({'message': '播放状态已保存'}), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'保存失败: {str(e)}'}), 500


@settings_bp.route('/playback', methods=['GET'])
@jwt_required()
def get_playback_state():
    """Get last playback state (called when app starts)"""
    current_user_id = get_jwt_identity()
    
    settings = UserSettings.query.filter_by(user_id=current_user_id).first()
    
    if not settings:
        return jsonify({
            'song': None,
            'position': 0,
            'volume': 80,
            'play_mode': 'sequential'
        }), 200
    
    last_song = None
    if settings.last_song_id:
        song = Song.query.filter_by(id=settings.last_song_id, user_id=current_user_id).first()
        if song:
            last_song = song.to_dict()
    
    return jsonify({
        'song': last_song,
        'position': settings.last_position,
        'volume': settings.volume,
        'play_mode': settings.play_mode
    }), 200
