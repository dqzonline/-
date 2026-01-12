"""
Lyrics Routes - LRC Lyrics Management API
"""
from flask import request, jsonify
from flask_jwt_extended import jwt_required, get_jwt_identity

from . import lyrics_bp
from models import db, Song, Lyrics


@lyrics_bp.route('/song/<int:song_id>', methods=['GET'])
@jwt_required()
def get_lyrics(song_id):
    """Get lyrics for a song"""
    current_user_id = get_jwt_identity()
    
    # Verify song belongs to user
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    lyrics = Lyrics.query.filter_by(song_id=song_id).first()
    
    if not lyrics:
        return jsonify({'error': '该歌曲没有歌词'}), 404
    
    return jsonify({'lyrics': lyrics.to_dict()}), 200


@lyrics_bp.route('/song/<int:song_id>', methods=['POST'])
@jwt_required()
def add_lyrics(song_id):
    """Add lyrics to a song"""
    current_user_id = get_jwt_identity()
    
    # Verify song belongs to user
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    # Check if lyrics already exist
    existing = Lyrics.query.filter_by(song_id=song_id).first()
    if existing:
        return jsonify({'error': '该歌曲已有歌词，请使用更新接口'}), 409
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    content = data.get('content', '').strip()
    
    if not content:
        return jsonify({'error': '歌词内容不能为空'}), 400
    
    try:
        lyrics = Lyrics(
            song_id=song_id,
            content=content,
            offset=data.get('offset', 0),
            language=data.get('language', '').strip() or None
        )
        
        db.session.add(lyrics)
        db.session.commit()
        
        return jsonify({
            'message': '歌词添加成功',
            'lyrics': lyrics.to_dict()
        }), 201
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'添加失败: {str(e)}'}), 500


@lyrics_bp.route('/song/<int:song_id>', methods=['PUT'])
@jwt_required()
def update_lyrics(song_id):
    """Update lyrics for a song"""
    current_user_id = get_jwt_identity()
    
    # Verify song belongs to user
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    lyrics = Lyrics.query.filter_by(song_id=song_id).first()
    
    if not lyrics:
        return jsonify({'error': '该歌曲没有歌词'}), 404
    
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    try:
        if 'content' in data:
            content = data['content'].strip()
            if not content:
                return jsonify({'error': '歌词内容不能为空'}), 400
            lyrics.content = content
        
        if 'offset' in data:
            lyrics.offset = data['offset']
        
        if 'language' in data:
            lyrics.language = data['language'].strip() or None
        
        db.session.commit()
        
        return jsonify({
            'message': '歌词更新成功',
            'lyrics': lyrics.to_dict()
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@lyrics_bp.route('/song/<int:song_id>', methods=['DELETE'])
@jwt_required()
def delete_lyrics(song_id):
    """Delete lyrics for a song"""
    current_user_id = get_jwt_identity()
    
    # Verify song belongs to user
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    lyrics = Lyrics.query.filter_by(song_id=song_id).first()
    
    if not lyrics:
        return jsonify({'error': '该歌曲没有歌词'}), 404
    
    try:
        db.session.delete(lyrics)
        db.session.commit()
        
        return jsonify({'message': '歌词删除成功'}), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'删除失败: {str(e)}'}), 500


@lyrics_bp.route('/song/<int:song_id>/offset', methods=['PUT'])
@jwt_required()
def update_lyrics_offset(song_id):
    """Update lyrics offset for a song"""
    current_user_id = get_jwt_identity()
    
    # Verify song belongs to user
    song = Song.query.filter_by(id=song_id, user_id=current_user_id).first()
    if not song:
        return jsonify({'error': '歌曲不存在'}), 404
    
    lyrics = Lyrics.query.filter_by(song_id=song_id).first()
    
    if not lyrics:
        return jsonify({'error': '该歌曲没有歌词'}), 404
    
    data = request.get_json()
    
    if not data or 'offset' not in data:
        return jsonify({'error': '请提供偏移量'}), 400
    
    try:
        lyrics.offset = data['offset']
        db.session.commit()
        
        return jsonify({
            'message': '偏移量更新成功',
            'offset': lyrics.offset
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': f'更新失败: {str(e)}'}), 500


@lyrics_bp.route('/parse', methods=['POST'])
@jwt_required()
def parse_lrc():
    """Parse LRC content and return structured lyrics"""
    data = request.get_json()
    
    if not data:
        return jsonify({'error': '请求数据无效'}), 400
    
    content = data.get('content', '').strip()
    
    if not content:
        return jsonify({'error': 'LRC内容不能为空'}), 400
    
    try:
        parsed_lyrics = []
        metadata = {}
        
        for line in content.split('\n'):
            line = line.strip()
            if not line:
                continue
            
            # Parse metadata tags like [ti:Title], [ar:Artist]
            if line.startswith('[') and ':' in line and ']' in line:
                tag_end = line.index(']')
                tag_content = line[1:tag_end]
                
                if ':' in tag_content:
                    parts = tag_content.split(':', 1)
                    tag_name = parts[0].lower()
                    tag_value = parts[1] if len(parts) > 1 else ''
                    
                    # Check if it's a metadata tag
                    if tag_name in ['ti', 'ar', 'al', 'by', 'offset']:
                        metadata[tag_name] = tag_value
                        continue
            
            # Parse time tags like [00:12.34]
            import re
            time_pattern = r'\[(\d{2}):(\d{2})\.(\d{2,3})\]'
            matches = list(re.finditer(time_pattern, line))
            
            if matches:
                # Get the text after all time tags
                last_match = matches[-1]
                text = line[last_match.end():].strip()
                
                # Create entry for each time tag
                for match in matches:
                    minutes = int(match.group(1))
                    seconds = int(match.group(2))
                    milliseconds = int(match.group(3))
                    
                    # Handle 2-digit vs 3-digit milliseconds
                    if len(match.group(3)) == 2:
                        milliseconds *= 10
                    
                    time_ms = (minutes * 60 + seconds) * 1000 + milliseconds
                    
                    parsed_lyrics.append({
                        'time': time_ms,
                        'text': text
                    })
        
        # Sort by time
        parsed_lyrics.sort(key=lambda x: x['time'])
        
        return jsonify({
            'metadata': metadata,
            'lyrics': parsed_lyrics
        }), 200
        
    except Exception as e:
        return jsonify({'error': f'解析失败: {str(e)}'}), 500
