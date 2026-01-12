# Qt Music Player

一个基于 Qt 5 的跨平台桌面音乐播放器，支持用户登录、音乐库管理、LRC 歌词同步显示等功能。

## 功能特点

### 核心功能
- 🎵 **音频播放**: 支持 MP3、WAV、FLAC、AAC、OGG、M4A、WMA 等格式
- ⏯️ **播放控制**: 播放/暂停/停止、快进快退、进度条拖动
- 🔊 **音量控制**: 音量调节、静音切换
- 🔀 **播放模式**: 顺序播放、列表循环、单曲循环、随机播放

### 用户系统
- 👤 **用户登录/注册**: 安全的用户认证系统
- 📚 **个人音乐库**: 每个用户独立的音乐收藏
- ⚙️ **设置同步**: 播放设置云端同步

### 音乐管理
- ➕ **添加歌曲**: 手动添加歌曲信息和文件路径
- ✏️ **编辑元数据**: 修改歌曲标题、艺术家、专辑等
- 📋 **播放列表**: 创建、编辑、删除播放列表
- 🔍 **搜索过滤**: 按标题、艺术家、专辑搜索

### 歌词功能
- 📝 **LRC 歌词**: 支持 LRC 格式歌词文件
- ⏱️ **同步滚动**: 歌词与音频实时同步
- ⚡ **偏移调整**: 手动调整歌词偏移量

### 界面交互
- 🖥️ **现代 UI**: 深色主题，美观易用
- 🔔 **系统托盘**: 最小化到托盘，后台播放
- 📢 **桌面通知**: 歌曲切换通知

## 系统架构

```
┌─────────────────────────────────────────────────────────┐
│                     Qt 客户端                            │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐   │
│  │ 播放控制  │ │ 音乐管理  │ │ 歌词显示  │ │ UI交互   │   │
│  └──────────┘ └──────────┘ └──────────┘ └──────────┘   │
│                         │                               │
│                    HTTP/REST API                        │
└─────────────────────────┼───────────────────────────────┘
                          │
┌─────────────────────────┼───────────────────────────────┐
│                    Flask 服务器                          │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌──────────┐   │
│  │ 用户认证  │ │ 歌曲管理  │ │ 歌词管理  │ │ 播放列表  │   │
│  └──────────┘ └──────────┘ └──────────┘ └──────────┘   │
│                         │                               │
│                      MySQL                              │
└─────────────────────────────────────────────────────────┘
```

## 目录结构

```
qt-music-player/
├── client/                 # Qt 客户端
│   ├── include/           # 头文件
│   ├── src/               # 源文件
│   ├── forms/             # UI 表单文件
│   ├── resources/         # 资源文件（图标等）
│   └── QtMusicPlayer.pro  # Qt 项目文件
├── server/                # Flask 服务器
│   ├── routes/            # API 路由
│   ├── app.py             # 主应用
│   ├── models.py          # 数据库模型
│   ├── config.py          # 配置文件
│   ├── database.sql       # 数据库架构
│   └── requirements.txt   # Python 依赖
├── scripts/               # 部署脚本
│   ├── install_dependencies.sh
│   ├── setup_database.sh
│   ├── start_server.sh
│   ├── build_client.sh
│   └── deploy.sh
└── README.md
```

## 快速开始

### 系统要求

- **操作系统**: Linux (Ubuntu 18.04+, Debian 10+, Fedora 30+, Arch)
- **Qt**: 5.12 或更高版本
- **MySQL**: 5.7 或更高版本
- **Python**: 3.7 或更高版本
- **GCC**: 7.0 或更高版本

### 一键部署

```bash
# 克隆项目
git clone <repository-url>
cd qt-music-player

# 运行完整部署脚本（需要 sudo）
./scripts/deploy.sh
```

### 手动安装

#### 1. 安装依赖

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install -y \
    qt5-qmake qtbase5-dev qtmultimedia5-dev \
    libqt5multimedia5-plugins qttools5-dev-tools \
    mysql-server mysql-client libmysqlclient-dev \
    python3 python3-pip python3-venv \
    build-essential git
```

**Fedora:**
```bash
sudo dnf install -y \
    qt5-qtbase-devel qt5-qtmultimedia-devel \
    qt5-qttools-devel qt5-qtbase-mysql \
    mysql-server mysql-devel \
    python3 python3-pip \
    gcc-c++ make git
```

**Arch Linux:**
```bash
sudo pacman -S \
    qt5-base qt5-multimedia qt5-tools \
    mariadb mariadb-clients \
    python python-pip \
    base-devel git
```

#### 2. 配置 MySQL

```bash
# 启动 MySQL
sudo systemctl start mysql
sudo systemctl enable mysql

# 安全配置
sudo mysql_secure_installation

# 创建数据库
mysql -u root -p < server/database.sql
```

#### 3. 配置服务器

```bash
cd server

# 创建虚拟环境
python3 -m venv venv
source venv/bin/activate

# 安装依赖
pip install -r requirements.txt

# 配置环境变量
cp .env.example .env
# 编辑 .env 文件，设置数据库连接信息
```

#### 4. 构建客户端

```bash
cd client

# 使用 qmake 生成 Makefile
qmake QtMusicPlayer.pro

# 编译
make -j$(nproc)

# 可执行文件位于 bin/QtMusicPlayer
```

## 运行

### 启动服务器

**开发模式:**
```bash
./scripts/start_server.sh
```

**生产模式:**
```bash
./scripts/start_server.sh production
```

### 运行客户端

```bash
./client/bin/QtMusicPlayer
```

## API 文档

### 认证 API

| 方法 | 端点 | 描述 |
|------|------|------|
| POST | `/api/auth/register` | 用户注册 |
| POST | `/api/auth/login` | 用户登录 |
| POST | `/api/auth/refresh` | 刷新令牌 |
| GET | `/api/auth/profile` | 获取用户信息 |
| PUT | `/api/auth/profile` | 更新用户信息 |

### 歌曲 API

| 方法 | 端点 | 描述 |
|------|------|------|
| GET | `/api/songs` | 获取歌曲列表 |
| GET | `/api/songs/:id` | 获取歌曲详情 |
| POST | `/api/songs` | 添加歌曲 |
| PUT | `/api/songs/:id` | 更新歌曲 |
| DELETE | `/api/songs/:id` | 删除歌曲 |
| POST | `/api/songs/:id/play` | 记录播放 |

### 歌词 API

| 方法 | 端点 | 描述 |
|------|------|------|
| GET | `/api/lyrics/song/:id` | 获取歌词 |
| POST | `/api/lyrics/song/:id` | 添加歌词 |
| PUT | `/api/lyrics/song/:id` | 更新歌词 |
| DELETE | `/api/lyrics/song/:id` | 删除歌词 |

### 播放列表 API

| 方法 | 端点 | 描述 |
|------|------|------|
| GET | `/api/playlists` | 获取播放列表 |
| POST | `/api/playlists` | 创建播放列表 |
| PUT | `/api/playlists/:id` | 更新播放列表 |
| DELETE | `/api/playlists/:id` | 删除播放列表 |

## LRC 歌词格式

支持标准 LRC 格式：

```
[ti:歌曲标题]
[ar:艺术家]
[al:专辑]
[by:歌词制作者]
[offset:0]

[00:00.00]歌词第一行
[00:05.50]歌词第二行
[00:10.00]歌词第三行
```

### 支持的标签
- `[ti:标题]` - 歌曲标题
- `[ar:艺术家]` - 艺术家
- `[al:专辑]` - 专辑名
- `[by:作者]` - 歌词制作者
- `[offset:毫秒]` - 全局偏移量

### 时间格式
- `[mm:ss.xx]` - 分:秒.百分秒
- `[mm:ss:xx]` - 分:秒:百分秒
- `[mm:ss.xxx]` - 分:秒.毫秒

## 配置说明

### 服务器配置 (.env)

```ini
# Flask 配置
FLASK_ENV=development
SECRET_KEY=your-secret-key

# 数据库配置
MYSQL_HOST=localhost
MYSQL_PORT=3306
MYSQL_USER=root
MYSQL_PASSWORD=password
MYSQL_DATABASE=qt_music_player

# JWT 配置
JWT_SECRET_KEY=your-jwt-secret

# 上传目录
UPLOAD_FOLDER=/var/music-player/uploads
```

### 客户端配置

客户端配置存储在 `~/.config/QtMusicPlayer/QtMusicPlayer.conf`：

```ini
[server]
url=http://localhost:5000

[auth]
username=
token=
remember=true

[playback]
volume=80
mode=sequential
show_lyrics=true

[ui]
theme=dark
minimize_to_tray=true
```

## 故障排除

### 常见问题

1. **无法连接服务器**
   - 检查服务器是否运行: `curl http://localhost:5000/api/health`
   - 检查防火墙设置

2. **数据库连接失败**
   - 确认 MySQL 服务运行: `sudo systemctl status mysql`
   - 检查 .env 中的数据库配置

3. **音频无法播放**
   - 确认安装了 Qt 多媒体插件
   - 检查音频文件路径是否正确

4. **歌词不同步**
   - 使用歌词面板的 +/- 按钮调整偏移量
   - 每次调整 100ms

### 日志查看

```bash
# 服务器日志
sudo journalctl -u qt-music-player -f

# MySQL 日志
sudo tail -f /var/log/mysql/error.log
```

## 开发指南

### 添加新功能

1. **服务器端**
   - 在 `server/routes/` 添加新路由
   - 在 `server/models.py` 添加新模型

2. **客户端**
   - 在 `client/include/` 添加头文件
   - 在 `client/src/` 添加实现
   - 更新 `QtMusicPlayer.pro`

### 代码规范

- C++: 使用 Qt 代码风格
- Python: 遵循 PEP 8
- 提交信息: 使用中文描述

## 许可证

MIT License

## 致谢

- Qt Framework
- Flask
- MySQL
