#!/bin/bash
# Qt Music Player - Build Client Script
# This script builds the Qt client application

set -e

# Get the directory of this script
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_DIR="$( cd "$SCRIPT_DIR/.." && pwd )"
CLIENT_DIR="$PROJECT_DIR/client"

echo "========================================"
echo "Qt Music Player - 构建客户端"
echo "========================================"

cd "$CLIENT_DIR"

# Create build directory
BUILD_DIR="$CLIENT_DIR/build"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Check for qmake
if command -v qmake &> /dev/null; then
    QMAKE="qmake"
elif command -v qmake-qt5 &> /dev/null; then
    QMAKE="qmake-qt5"
else
    echo "错误: 未找到 qmake。请确保已安装 Qt5 开发工具。"
    exit 1
fi

echo "使用 qmake: $QMAKE"
echo ""

# Run qmake
echo "运行 qmake..."
$QMAKE "$CLIENT_DIR/QtMusicPlayer.pro" -spec linux-g++ CONFIG+=release

# Build
echo "编译项目..."
CORES=$(nproc 2>/dev/null || echo 2)
make -j$CORES

echo ""
echo "========================================"
echo "构建完成！"
echo "========================================"
echo ""
echo "可执行文件位置: $CLIENT_DIR/bin/QtMusicPlayer"
echo ""
echo "运行方式:"
echo "  $CLIENT_DIR/bin/QtMusicPlayer"
