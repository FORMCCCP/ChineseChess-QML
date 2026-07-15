#!/bin/bash
#==================================================================
#  Chinese Chess Game - 一键安装脚本
#  用法: sudo ./install.sh
#  功能: 将程序安装到 /opt/Chinese_Chess_Game，
#        并在系统中注册桌面快捷方式和应用菜单入口
#==================================================================

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
INSTALL_PREFIX="/opt/Chinese_Chess_Game"
BIN_NAME="appChinese_Chess_Game"
DESKTOP_FILE="deploy/Chinese-Chess-Game.desktop"
ICON_FILE="images/icon.png"

# ---------- 颜色输出 ----------
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

print_info()  { echo -e "${GREEN}[INFO]${NC}  $1"; }
print_warn()  { echo -e "${YELLOW}[WARN]${NC}  $1"; }
print_error() { echo -e "${RED}[ERROR]${NC} $1"; }

# ---------- 权限检查 ----------
if [ "$EUID" -ne 0 ]; then
    print_error "请使用 root 权限运行此脚本: sudo ./install.sh"
    exit 1
fi

# ---------- 构建检查 ----------
BUILD_DIR=""
for d in "$PROJECT_DIR/build/"*; do
    if [ -f "$d/$BIN_NAME" ]; then
        BUILD_DIR="$d"
        break
    fi
done

if [ -z "$BUILD_DIR" ]; then
    print_info "未找到编译产物，开始构建..."
    cd "$PROJECT_DIR"
    cmake -B build/release -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$INSTALL_PREFIX"
    cmake --build build/release --parallel
    BUILD_DIR="$PROJECT_DIR/build/release"
else
    print_info "找到已有构建: $BUILD_DIR"
fi

# ---------- 安装 ----------
print_info "安装到 $INSTALL_PREFIX ..."

# 1. 创建目标目录
mkdir -p "$INSTALL_PREFIX"
mkdir -p "$INSTALL_PREFIX/engine"

# 2. 安装可执行文件
cp -f "$BUILD_DIR/$BIN_NAME" "$INSTALL_PREFIX/"
chmod 755 "$INSTALL_PREFIX/$BIN_NAME"

# 3. 复制引擎文件
cp -rf "$PROJECT_DIR/engine/"* "$INSTALL_PREFIX/engine/"

# 4. 安装桌面文件
cp -f "$PROJECT_DIR/$DESKTOP_FILE" /usr/share/applications/
chmod 644 /usr/share/applications/Chinese-Chess-Game.desktop

# 5. 安装图标 (多个尺寸，使用同一张 PNG 兜底)
for size in 32 48 64 128 256; do
    icon_dir="/usr/share/icons/hicolor/${size}x${size}/apps"
    mkdir -p "$icon_dir"
    cp -f "$PROJECT_DIR/$ICON_FILE" "$icon_dir/Chinese-Chess-Game.png"
    chmod 644 "$icon_dir/Chinese-Chess-Game.png"
done

# 6. 刷新桌面缓存
if command -v update-desktop-database &>/dev/null; then
    update-desktop-database /usr/share/applications/ 2>/dev/null || true
fi
if command -v gtk-update-icon-cache &>/dev/null; then
    gtk-update-icon-cache /usr/share/icons/hicolor/ 2>/dev/null || true
fi

print_info "安装完成！"
print_info "你现在可以从系统应用菜单中找到「中国象棋 / Chinese Chess Game」并运行。"
print_info "也可以直接在终端运行: $INSTALL_PREFIX/$BIN_NAME"
