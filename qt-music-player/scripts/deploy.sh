#!/bin/bash
# Qt Music Player - Full Deployment Script
# This script performs a complete deployment

set -e

echo "========================================"
echo "Qt Music Player - 完整部署脚本"
echo "========================================"
echo ""

# Get the directory of this script
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

# Step 1: Install dependencies
echo "[1/4] 安装系统依赖..."
sudo "$SCRIPT_DIR/install_dependencies.sh"

# Step 2: Setup database
echo ""
echo "[2/4] 设置数据库..."
"$SCRIPT_DIR/setup_database.sh"

# Step 3: Build client
echo ""
echo "[3/4] 构建客户端..."
"$SCRIPT_DIR/build_client.sh"

# Step 4: Setup systemd service (optional)
echo ""
echo "[4/4] 配置系统服务..."

read -p "是否创建 systemd 服务以自动启动服务器? (y/n): " CREATE_SERVICE

if [ "$CREATE_SERVICE" == "y" ] || [ "$CREATE_SERVICE" == "Y" ]; then
    PROJECT_DIR="$( cd "$SCRIPT_DIR/.." && pwd )"
    
    sudo tee /etc/systemd/system/qt-music-player.service > /dev/null <<EOF
[Unit]
Description=Qt Music Player API Server
After=network.target mysql.service

[Service]
Type=simple
User=$USER
WorkingDirectory=$PROJECT_DIR/server
Environment=PATH=$PROJECT_DIR/server/venv/bin
ExecStart=$PROJECT_DIR/server/venv/bin/gunicorn -w 4 -b 0.0.0.0:5000 app:app
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
EOF

    sudo systemctl daemon-reload
    sudo systemctl enable qt-music-player
    sudo systemctl start qt-music-player
    
    echo "systemd 服务已创建并启动"
fi

echo ""
echo "========================================"
echo "部署完成！"
echo "========================================"
echo ""
echo "服务器状态:"
if systemctl is-active --quiet qt-music-player 2>/dev/null; then
    echo "  API 服务器: 运行中 (http://localhost:5000)"
else
    echo "  API 服务器: 未运行"
    echo "  启动命令: $SCRIPT_DIR/start_server.sh"
fi
echo ""
echo "客户端:"
echo "  运行命令: $PROJECT_DIR/client/bin/QtMusicPlayer"
echo ""
echo "管理命令:"
echo "  启动服务器: sudo systemctl start qt-music-player"
echo "  停止服务器: sudo systemctl stop qt-music-player"
echo "  查看日志: sudo journalctl -u qt-music-player -f"
