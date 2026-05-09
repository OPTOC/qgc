# QGroundControl Linux 构建指南

本文档记录在 Linux 环境下从源码构建 QGroundControl 发布版本的操作流程。

## 环境准备

### 系统要求
- Linux x86_64 (Ubuntu 20.04 或更高版本)
- Qt 5.15.2 (项目要求)
- GCC/G++ 9+ 或 Clang
- CMake 3.10+

### 安装依赖

```bash
# 系统基础依赖
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    git \
    patchelf \
    rsync \
    wget

# Qt 相关（使用 aqtinstall 安装 Qt 5.15.2）
pip3 install aqtinstall
aqt install-qt linux desktop 5.15.2 gcc_64 -m all -O /home/zjh/Qt5.15.2

# GStreamer（视频流支持）
sudo apt-get install -y \
    libgstreamer1.0-dev \
    libgstreamer-plugins-base1.0-dev \
    libgstreamer1.0-0

# SDL2
sudo apt-get install -y libsdl2-dev

# 可选：ccache 加速编译
sudo apt-get install -y ccache
```

## 构建步骤

### 1. 克隆源码（如尚未克隆）
```bash
git clone https://github.com/YOUR_REPO/qgc-4.3-leader-follow-swarm.git
cd qgc-4.3-leader-follow-swarm
git submodule update --init --recursive
```

### 2. 安装 Qt 5.15.2
```bash
# 安装到本地目录（无需 sudo）
pip3 install aqtinstall
aqt install-qt linux desktop 5.15.2 gcc_64 -m all -O ~/Qt5.15.2
```

### 3. 创建构建目录
```bash
mkdir build-release
cd build-release
```

### 4. qmake 配置
```bash
# 设置 Qt 路径
export PATH="$HOME/Qt5.15.2/5.15.2/gcc_64/bin:$PATH"

# 配置项目（禁用 LTO 以避免 GCC 版本兼容性问题）
qmake -r ../qgroundcontrol.pro CONFIG+=installer CONFIG+=DailyBuild
```

**注意**：构建过程中如果遇到 `-Wstringop-truncation` 或 `-Wmaybe-uninitialized` 误报错误，需要在 `QGCCommon.pri` 的 Linux 构建配置中添加以下编译选项：

```bash
# 编辑 QGCCommon.pri 文件，在 linux-g++ 分支的 QMAKE_CXXFLAGS_WARN_ON 中添加：
QMAKE_CXXFLAGS_WARN_ON += -Werror \
    -Wno-stringop-truncation \   # GCC 10 false positive
    -Wno-maybe-uninitialized     # GCC 10 false positive
```

### 5. 编译
```bash
make -j$(nproc)
```
编译完成后，可执行文件位于 `build-release/staging/QGroundControl`

### 6. 生成 AppImage（可选）

```bash
bash deploy/create_linux_appimage.sh $(pwd) ./staging ./package
```

生成的 AppImage 文件位于：`build-release/package/QGroundControl.AppImage`

## 产物位置

| 产物 | 路径 |
|------|------|
| 可执行文件 | `build-release/staging/QGroundControl` |
| AppImage | `build-release/package/QGroundControl.AppImage` |
| 临时构建文件 | `build-release/` |

## 运行

```bash
# 直接运行可执行文件
./build-release/staging/QGroundControl

# 或运行 AppImage
chmod +x build-release/package/QGroundControl.AppImage
./build-release/package/QGroundControl.AppImage
```

## 常见问题

### Q1: `Unsupported Qt version, 5.15 is required`
系统自带的 Qt 版本低于 5.15。需要安装 Qt 5.15.2：
```bash
aqt install-qt linux desktop 5.15.2 gcc_64 -m all -O ~/Qt5.15.2
```
然后使用完整路径调用 qmake：
```bash
~/Qt5.15.2/5.15.2/gcc_64/bin/qmake ...
```

### Q2: LTO 链接错误 `bytecode stream generated with GCC compiler older than 10.0`
这是因为项目中 shapelib 库的 C 文件与 GCC 10+ 的 LTO 插件不兼容。解决方案：在 `QGCCommon.pri` 中注释掉 `CONFIG += ltcg` 行。

### Q3: 编译警告被当作错误（`-Werror`）
GCC 10+ 对某些代码模式产生误报警告。在 `QGCCommon.pri` 的 `-Werror` 行中添加：
```
-Wno-stringop-truncation \
-Wno-maybe-uninitialized \
```

## 构建配置说明

| CONFIG 选项 | 说明 |
|------------|------|
| `installer` | 生成安装版构建（设置 DESTDIR=staging） |
| `DailyBuild` | Daily 构建版本，版本号包含 git hash |
| `CONFIG+=StableBuild` | 替换为 Stable 构建版本 |

## 本次构建记录

- **构建日期**: 2026-04-20
- **Qt 版本**: 5.15.2
- **构建类型**: Daily Build
- **Git Commit**: 3d25d677f
- **修改说明**:
  - 禁用了 LTO（`CONFIG -= ltcg`），避免 GCC 10 LTO 兼容性错误
  - 禁用了 `-Wstringop-truncation` 和 `-Wmaybe-uninitialized` 警告（GCC 10 误报）
