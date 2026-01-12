#!/bin/bash
# Qt Music Player - Database Setup Script
# This script sets up the MySQL database

set -e

echo "========================================"
echo "Qt Music Player - 数据库设置脚本"
echo "========================================"

# Default values
DB_HOST="localhost"
DB_PORT="3306"
DB_NAME="qt_music_player"
DB_USER="music_player"
DB_PASSWORD=""

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        --host)
            DB_HOST="$2"
            shift 2
            ;;
        --port)
            DB_PORT="$2"
            shift 2
            ;;
        --name)
            DB_NAME="$2"
            shift 2
            ;;
        --user)
            DB_USER="$2"
            shift 2
            ;;
        --password)
            DB_PASSWORD="$2"
            shift 2
            ;;
        *)
            echo "未知选项: $1"
            exit 1
            ;;
    esac
done

# Prompt for MySQL root password
echo ""
read -sp "请输入 MySQL root 密码: " MYSQL_ROOT_PASSWORD
echo ""

# Generate random password for database user if not provided
if [ -z "$DB_PASSWORD" ]; then
    DB_PASSWORD=$(openssl rand -base64 12)
    echo "为用户 '$DB_USER' 生成随机密码: $DB_PASSWORD"
    echo "请保存此密码！"
fi

# Get the directory of this script
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_DIR="$( cd "$SCRIPT_DIR/.." && pwd )"

echo ""
echo "数据库配置:"
echo "  主机: $DB_HOST"
echo "  端口: $DB_PORT"
echo "  数据库名: $DB_NAME"
echo "  用户名: $DB_USER"
echo ""

# Create database and user
echo "创建数据库和用户..."
mysql -h "$DB_HOST" -P "$DB_PORT" -u root -p"$MYSQL_ROOT_PASSWORD" <<EOF
CREATE DATABASE IF NOT EXISTS $DB_NAME CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
CREATE USER IF NOT EXISTS '$DB_USER'@'%' IDENTIFIED BY '$DB_PASSWORD';
GRANT ALL PRIVILEGES ON $DB_NAME.* TO '$DB_USER'@'%';
FLUSH PRIVILEGES;
EOF

# Import schema
echo "导入数据库架构..."
mysql -h "$DB_HOST" -P "$DB_PORT" -u root -p"$MYSQL_ROOT_PASSWORD" "$DB_NAME" < "$PROJECT_DIR/server/database.sql"

# Create .env file
echo "创建服务器配置文件..."
cat > "$PROJECT_DIR/server/.env" <<EOF
# Qt Music Player Server Configuration
FLASK_ENV=production
SECRET_KEY=$(openssl rand -hex 32)
JWT_SECRET_KEY=$(openssl rand -hex 32)

# MySQL Database Configuration
MYSQL_HOST=$DB_HOST
MYSQL_PORT=$DB_PORT
MYSQL_USER=$DB_USER
MYSQL_PASSWORD=$DB_PASSWORD
MYSQL_DATABASE=$DB_NAME

# File Upload Configuration
UPLOAD_FOLDER=/var/music-player/uploads
EOF

echo ""
echo "========================================"
echo "数据库设置完成！"
echo "========================================"
echo ""
echo "配置信息已保存到: $PROJECT_DIR/server/.env"
echo ""
echo "数据库连接信息:"
echo "  主机: $DB_HOST"
echo "  端口: $DB_PORT"
echo "  数据库名: $DB_NAME"
echo "  用户名: $DB_USER"
echo "  密码: $DB_PASSWORD"
