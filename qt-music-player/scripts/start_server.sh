#!/bin/bash
# Qt Music Player - Start Server Script
# This script starts the Flask API server

set -e

# Get the directory of this script
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_DIR="$( cd "$SCRIPT_DIR/.." && pwd )"
SERVER_DIR="$PROJECT_DIR/server"

echo "========================================"
echo "Qt Music Player - 启动服务器"
echo "========================================"

# Check for virtual environment
VENV_DIR="$SERVER_DIR/venv"
if [ ! -d "$VENV_DIR" ]; then
    echo "创建 Python 虚拟环境..."
    python3 -m venv "$VENV_DIR"
fi

# Activate virtual environment
source "$VENV_DIR/bin/activate"

# Install/update dependencies
echo "安装 Python 依赖..."
pip install -q -r "$SERVER_DIR/requirements.txt"

# Create upload directories
echo "创建上传目录..."
sudo mkdir -p /var/music-player/uploads/{music,lyrics,covers}
sudo chown -R $USER:$USER /var/music-player

# Load environment variables
if [ -f "$SERVER_DIR/.env" ]; then
    export $(cat "$SERVER_DIR/.env" | grep -v '^#' | xargs)
fi

# Determine run mode
MODE=${1:-development}

cd "$SERVER_DIR"

if [ "$MODE" == "production" ]; then
    echo "以生产模式启动服务器..."
    echo "服务器地址: http://0.0.0.0:5000"
    gunicorn -w 4 -b 0.0.0.0:5000 app:app
else
    echo "以开发模式启动服务器..."
    echo "服务器地址: http://localhost:5000"
    export FLASK_ENV=development
    export FLASK_DEBUG=1
    python app.py
fi
