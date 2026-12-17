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

## 常用 Linux 操作与快捷键

### 终端快捷键（bash / WSL）

| 按键 | 作用 |
|---|---|
| `Tab` | 自动补全文件名、命令、目录 |
| `Ctrl + C` | 终止当前正在运行的程序（万能刹车） |
| `Ctrl + L` | 清屏（等价于 `clear`） |
| `Ctrl + D` | 结束输入 / 退出当前 shell |
| `Ctrl + Z` | 把前台程序挂到后台暂停，`fg` 恢复 |
| `Ctrl + R` | 反向搜索历史命令，回车执行 |
| `↑` / `↓` | 翻看历史命令 |
| `Ctrl + Shift + C` | 复制选中内容 |
| `Ctrl + Shift + V` / 右键 | 粘贴 |
| `Ctrl + Shift + T` | 新开标签页 |
| `Ctrl + Shift + W` | 关闭当前标签页 |
| `!!` | 重复上一条命令；`sudo !!` 用管理员重跑上一条 |

### 文件与目录

```bash
ls -la              # 列出所有文件（含隐藏文件）
pwd                 # 查看当前所在路径
cd ~                # 回到家目录
cd ..               # 回到上一级目录
mkdir 目录名        # 新建目录
mkdir -p a/b/c      # 递归创建多级目录
cp 源 目标          # 复制文件；cp -r 复制目录
mv 旧 新            # 移动 / 重命名
rm 文件名           # 删除文件
rm -rf 目录名       # 递归强制删除（谨慎使用）
touch 文件名        # 新建空文件
cat 文件名          # 查看文件全部内容
less 文件名         # 分页查看，按 q 退出
grep 关键词 文件    # 在文件里查找关键词
find . -name "*.cpp"   # 按名字查找文件
```

路径记号：`~` 家目录，`.` 当前目录，`..` 上一级目录，`/` 根目录。

### 进程与系统状态

```bash
ps aux | grep 关键词    # 查找进程
kill PID               # 结束指定进程
top / htop             # 实时查看 CPU、内存占用
jobs                   # 查看挂起的后台任务
fg                     # 把后台任务调回前台
df -h                  # 磁盘占用
free -h                # 内存占用
```

### 编辑器快捷键

**nano（推荐新手）**

| 按键 | 作用 |
|---|---|
| `Ctrl + O` | 保存（回车确认文件名） |
| `Ctrl + X` | 退出 |
| `Ctrl + K` | 剪切当前行 |
| `Ctrl + W` | 查找 |

**vim**

| 按键 | 作用 |
|---|---|
| `Esc` | 退出插入模式 |
| `i` | 进入插入模式 |
| `:wq` | 保存并退出 |
| `:q!` | 不保存退出 |
| `dd` | 删除当前行 |

### Git 常用

```bash
git status              # 查看改动
git add .               # 全部暂存
git commit -m "说明"    # 提交
git push                # 推送到远端
git pull --rebase       # 拉取并变基（push 被拒时先跑这个）
git log --oneline -5    # 查看最近提交
git clone 仓库地址.git  # 克隆仓库
```

### 包管理与权限

```bash
sudo 命令               # 以管理员身份执行
sudo apt install 包名    # 安装软件
sudo apt remove 包名     # 卸载软件
chmod +x 脚本.sh        # 赋予可执行权限
```

### 注意事项

- Linux 区分大小写：`Main.cpp` 和 `main.cpp` 是两个不同文件。
- 路径或文件名带空格时要用引号包起来：`mkdir "my project"`。
- `rm -rf` 删除后不进回收站，先 `ls` 确认再删。
- 在仓库根目录不要直接跑 `make` 或 `cmake`：CMake 工程在 `cmake_practice/` 子目录里，要先进去再 `cmake -B build -S .`。
