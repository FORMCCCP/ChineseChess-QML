#!/bin/bash
#==================================================================
#  Chinese Chess Game - 打包脚本
#  用法: ./build-package.sh
#  输出: deploy/Chinese-Chess-Game-<version>.tar.gz  (免安装便携包)
#        deploy/Chinese-Chess-Game-<version>.AppImage (可选)
#==================================================================

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
BIN_NAME="appChinese_Chess_Game"
VERSION="0.1"
PACKAGE_NAME="Chinese-Chess-Game-${VERSION}-linux-x64"
BUILD_TYPE="Release"
BUILD_DIR="$PROJECT_DIR/build/release"

# ---------- 颜色 ----------
GREEN='\033[0;32m'; NC='\033[0m'
print_info() { echo -e "${GREEN}[INFO]${NC}  $1"; }

# ---------- 构建 ----------
print_info "开始 $BUILD_TYPE 构建..."
cmake -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DCMAKE_INSTALL_PREFIX="/opt/Chinese_Chess_Game"
cmake --build "$BUILD_DIR" --parallel

# ---------- DESTDIR 安装到临时目录 ----------
TMP_ROOT="$SCRIPT_DIR/tmp_pkg"
rm -rf "$TMP_ROOT"
mkdir -p "$TMP_ROOT"

print_info "安装到临时目录..."
DESTDIR="$TMP_ROOT" cmake --install "$BUILD_DIR"

# 补装 engine / desktop / icon（CMake install 暂时没覆盖的部分用脚本补）
mkdir -p "$TMP_ROOT/opt/Chinese_Chess_Game/engine"
cp -rf "$PROJECT_DIR/engine/"* "$TMP_ROOT/opt/Chinese_Chess_Game/engine/"

mkdir -p "$TMP_ROOT/usr/share/applications"
cp -f "$PROJECT_DIR/deploy/Chinese-Chess-Game.desktop" \
      "$TMP_ROOT/usr/share/applications/"

for size in 32 48 64 128 256; do
    icon_dir="$TMP_ROOT/usr/share/icons/hicolor/${size}x${size}/apps"
    mkdir -p "$icon_dir"
    cp -f "$PROJECT_DIR/images/icon.png" "$icon_dir/Chinese-Chess-Game.png"
done

# ---------- 制作 tar.gz 安装包 ----------
print_info "制作 tar.gz 安装包..."
cd "$TMP_ROOT"

# 创建安装器脚本
cat > install.sh << 'INSTALLER_EOF'
#!/bin/bash
# 自动安装脚本 — 由 build-package.sh 生成
set -e
if [ "$EUID" -ne 0 ]; then
    echo "请使用 root 权限: sudo ./install.sh"
    exit 1
fi
echo "正在安装 Chinese Chess Game ..."
cp -rf opt/Chinese_Chess_Game /opt/
cp -f usr/share/applications/Chinese-Chess-Game.desktop /usr/share/applications/
cp -rf usr/share/icons/hicolor/* /usr/share/icons/hicolor/
if command -v update-desktop-database &>/dev/null; then
    update-desktop-database /usr/share/applications/ 2>/dev/null || true
fi
if command -v gtk-update-icon-cache &>/dev/null; then
    gtk-update-icon-cache /usr/share/icons/hicolor/ 2>/dev/null || true
fi
echo "安装完成！从应用菜单启动或运行: /opt/Chinese_Chess_Game/appChinese_Chess_Game"
INSTALLER_EOF
chmod 755 install.sh

tar czf "$SCRIPT_DIR/${PACKAGE_NAME}.tar.gz" \
    opt/ \
    usr/ \
    install.sh

rm -rf "$TMP_ROOT"

print_info "打包完成: deploy/${PACKAGE_NAME}.tar.gz"
print_info "安装方法:"
echo "  tar xzf ${PACKAGE_NAME}.tar.gz"
echo "  cd ${PACKAGE_NAME}"
echo "  sudo ./install.sh"

# ---------- (可选) AppImage ----------
if command -v linuxdeployqt &>/dev/null; then
    print_info "检测到 linuxdeployqt，尝试制作 AppImage..."
    # 此处可扩展 AppImage 制作流程
    print_warn "AppImage 制作暂未脚本化，请手动运行 linuxdeployqt"
fi
