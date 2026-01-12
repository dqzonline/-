"""
Qt Music Player Server - Main Application
Flask REST API Server with JWT Authentication
"""
import os
from flask import Flask, jsonify
from flask_cors import CORS
from flask_jwt_extended import JWTManager

from config import config
from models import db


def create_app(config_name=None):
    """Application factory"""
    if config_name is None:
        config_name = os.environ.get('FLASK_ENV', 'development')
    
    app = Flask(__name__)
    app.config.from_object(config[config_name])
    
    # Initialize extensions
    db.init_app(app)
    CORS(app, resources={r"/api/*": {"origins": "*"}})
    jwt = JWTManager(app)
    
    # JWT error handlers
    @jwt.expired_token_loader
    def expired_token_callback(jwt_header, jwt_payload):
        return jsonify({
            'error': '登录已过期，请重新登录',
            'code': 'token_expired'
        }), 401
    
    @jwt.invalid_token_loader
    def invalid_token_callback(error):
        return jsonify({
            'error': '无效的登录凭证',
            'code': 'invalid_token'
        }), 401
    
    @jwt.unauthorized_loader
    def missing_token_callback(error):
        return jsonify({
            'error': '请先登录',
            'code': 'authorization_required'
        }), 401
    
    # Register blueprints
    from routes import auth_bp, songs_bp, lyrics_bp, playlists_bp, settings_bp
    app.register_blueprint(auth_bp)
    app.register_blueprint(songs_bp)
    app.register_blueprint(lyrics_bp)
    app.register_blueprint(playlists_bp)
    app.register_blueprint(settings_bp)
    
    # Health check endpoint
    @app.route('/api/health', methods=['GET'])
    def health_check():
        return jsonify({
            'status': 'ok',
            'message': 'Qt Music Player API Server'
        }), 200
    
    # Error handlers
    @app.errorhandler(404)
    def not_found(error):
        return jsonify({'error': '接口不存在'}), 404
    
    @app.errorhandler(500)
    def internal_error(error):
        db.session.rollback()
        return jsonify({'error': '服务器内部错误'}), 500
    
    @app.errorhandler(413)
    def file_too_large(error):
        return jsonify({'error': '文件太大'}), 413
    
    # Create upload directories
    with app.app_context():
        upload_folder = app.config.get('UPLOAD_FOLDER', '/var/music-player/uploads')
        for folder in ['music', 'lyrics', 'covers']:
            folder_path = os.path.join(upload_folder, folder)
            os.makedirs(folder_path, exist_ok=True)
    
    return app


# Create application instance
app = create_app()


if __name__ == '__main__':
    # Create database tables
    with app.app_context():
        db.create_all()
    
    # Run development server
    app.run(host='0.0.0.0', port=5000, debug=True)
