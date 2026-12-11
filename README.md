# Ubuntu 学习记录

环境：Windows 11 23H2 + WSL2，Ubuntu 22.04.5 LTS（WSL 版本 3.0.5）

- 用户名：`zzx`
- 代码目录：`~/code`
- 工具链：gcc/g++、cmake、gdb、OpenCV 4.5.4、Python 3.10

## Day 1｜2026-12-03 环境搭建与第一次编译

### 完成的事

1. 安装 WSL2 并创建 Ubuntu 22.04.5 LTS 实例，设置用户 `zzx`。
2. 软件源替换为清华镜像，执行 `apt update && apt upgrade`。
3. 安装 `build-essential`、`git`、`cmake`、`gdb`、`python3-venv`。
4. 编写并运行第一个 C++ 程序，输出 `hello ubuntu`。
5. 安装 `libopencv-dev`（4.5.4），用 `pkg-config` 方式编译 OpenCV 程序，成功生成测试图 `test.jpg`。
6. 克隆本仓库，开始用 git 记录学习过程。

### 常用命令备忘

```bash
# 更新系统
sudo apt update && sudo apt upgrade -y

# 编译单个源文件
g++ main.cpp -o main && ./main

# 编译使用 OpenCV 的程序
g++ test.cpp -o test $(pkg-config --cflags --libs opencv4)

# 查看 OpenCV 版本
pkg-config --modversion opencv4

# 在 Windows 资源管理器里打开当前目录
explorer.exe .

# 从 Windows 侧关闭 WSL
wsl --shutdown
```

### 踩过的坑

- 用 `g++` 编译一个尚未创建的 `test.cpp`，报 `No such file or directory`。这是文件不存在，不是代码语法错误，先 `ls` 确认。
- `git clone` 用了网页编辑器的地址（`.../edit/main/README.md`），git 只认仓库根地址 `.../ubuntu_study_recording.git`。
- 输入密码时终端不显示任何字符（连星号都没有），属于正常现象。
- 终端里 `Ctrl+V` 不能粘贴，要用右键或 `Ctrl+Shift+V`。

### 待办

- 读图 → 灰度 → 边缘检测的完整示例
- CMake 多文件工程实践
- 摄像头：WSL 不支持直接访问，需 `usbipd-win` 做 USB 直通，或改用 Windows 端 OpenCV


## OpenCV + CMake + VSCode 环境搭建（Ubuntu 虚拟机版）

2026-12-11 ｜ 详见 [opencv_cmake_tutorial](./opencv_cmake_tutorial/README.md)

从 WSL 换到 VMware 虚拟机后重新搭了一遍 OpenCV C++ 开发环境，把踩过的坑整理成可复用的教程。

- 环境：VMware Workstation Pro 17.6.3 + Ubuntu 22.04.5（Xorg）+ OpenCV 4.5.4 + CMake 3.22.1 + g++
- 核心：`find_package(OpenCV REQUIRED)` 自动提供头文件路径与链接库，配合 `GLOB + foreach` 让每个 `.cpp` 自动生成一个可执行文件
- 配置：`.vscode/` 四件套（settings / c_cpp_properties / tasks / launch），支持 F5 调试、Ctrl+Shift+B 生成，接近 Visual Studio 的操作习惯
- 收录的坑：`void main()`、不存在的 `opencv2/geometry/2d.hpp`、`Can't initialize GTK backend`（任务不读 `.bashrc` 导致缺 `DISPLAY`）、`imread` 相对路径、`undefined reference`