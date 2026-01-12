#!/bin/bash
# Qt Music Player - Install Dependencies Script
# This script installs all required dependencies for the Qt Music Player

set -e

echo "========================================"
echo "Qt Music Player - 依赖安装脚本"
echo "========================================"

# Check if running as root
if [ "$EUID" -ne 0 ]; then
    echo "请使用 sudo 运行此脚本"
    exit 1
fi

# Detect package manager
if command -v apt-get &> /dev/null; then
    PKG_MANAGER="apt"
elif command -v dnf &> /dev/null; then
    PKG_MANAGER="dnf"
elif command -v yum &> /dev/null; then
    PKG_MANAGER="yum"
elif command -v pacman &> /dev/null; then
    PKG_MANAGER="pacman"
else
    echo "不支持的包管理器"
    exit 1
fi

echo "检测到包管理器: $PKG_MANAGER"

# Install packages based on package manager
case $PKG_MANAGER in
    apt)
        echo "更新软件包列表..."
        apt-get update
        
        echo "安装 Qt5 开发工具..."
        apt-get install -y \
            qt5-qmake \
            qtbase5-dev \
            qtmultimedia5-dev \
            libqt5multimedia5-plugins \
            qttools5-dev-tools \
            libqt5sql5-mysql
        
        echo "安装 MySQL..."
        apt-get install -y \
            mysql-server \
            mysql-client \
            libmysqlclient-dev
        
        echo "安装 Python 依赖..."
        apt-get install -y \
            python3 \
            python3-pip \
            python3-venv
        
        echo "安装构建工具..."
        apt-get install -y \
            build-essential \
            git \
            cmake
        ;;
        
    dnf|yum)
        echo "安装 Qt5 开发工具..."
        $PKG_MANAGER install -y \
            qt5-qtbase-devel \
            qt5-qtmultimedia-devel \
            qt5-qttools-devel \
            qt5-qtbase-mysql
        
        echo "安装 MySQL..."
        $PKG_MANAGER install -y \
            mysql-server \
            mysql-devel
        
        echo "安装 Python 依赖..."
        $PKG_MANAGER install -y \
            python3 \
            python3-pip
        
        echo "安装构建工具..."
        $PKG_MANAGER install -y \
            gcc-c++ \
            make \
            git \
            cmake
        ;;
        
    pacman)
        echo "安装 Qt5 开发工具..."
        pacman -S --noconfirm \
            qt5-base \
            qt5-multimedia \
            qt5-tools
        
        echo "安装 MySQL/MariaDB..."
        pacman -S --noconfirm \
            mariadb \
            mariadb-clients
        
        echo "安装 Python 依赖..."
        pacman -S --noconfirm \
            python \
            python-pip
        
        echo "安装构建工具..."
        pacman -S --noconfirm \
            base-devel \
            git \
            cmake
        ;;
esac

echo ""
echo "========================================"
echo "依赖安装完成！"
echo "========================================"
echo ""
echo "下一步："
echo "1. 配置 MySQL: sudo mysql_secure_installation"
echo "2. 创建数据库: mysql -u root -p < server/database.sql"
echo "3. 安装 Python 包: pip install -r server/requirements.txt"
echo "4. 构建客户端: cd client && qmake && make"
