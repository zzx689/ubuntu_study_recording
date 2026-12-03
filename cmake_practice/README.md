# CMake 最小工程实践

一个可以直接编译运行的多文件 C++ 项目，演示 CMake 的三个核心动作：列源文件、指定头文件目录、链接第三方库（这里用 OpenCV）。

## 目录结构

```
cmake_practice/
├── CMakeLists.txt      # 构建说明书
├── include/
│   └── greet.h         # 头文件（声明）
├── src/
│   ├── greet.cpp       # 实现
│   └── main.cpp        # 入口
└── build/              # 自动生成，不提交
```

头文件和实现分目录，是为了让"接口"和"实现"一眼分开。

## 编译运行

```bash
cmake -B build -S .      # 配置：产物输出到 build/，源码在当前目录
cmake --build build -j4  # 编译：-j4 四核并行
./build/demo             # 运行
```

预期输出：

```
Hello, zzx from CMake
OpenCV version: 4.5.4
saved out.jpg 320x200
```

## CMakeLists.txt 逐行说明

```cmake
cmake_minimum_required(VERSION 3.16)               # 最低 CMake 版本
project(cmake_practice VERSION 1.0 LANGUAGES CXX)  # 项目名，只用 C++

set(CMAKE_CXX_STANDARD 17)                         # 使用 C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON)                # 编译器不支持就报错

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)              # 导出编译数据库，供编辑器使用

find_package(OpenCV REQUIRED)                      # 查找 OpenCV，找不到直接失败

add_executable(demo                                # 生成可执行文件 demo
    src/main.cpp                                   # 所有 .cpp 都要列出来
    src/greet.cpp
)

target_include_directories(demo PRIVATE include)              # 头文件搜索路径
target_link_libraries(demo PRIVATE ${OpenCV_LIBS})            # 链接 OpenCV
```

三件事缺一不可：**列源文件 → 给头文件目录 → 挂链接库**。

## 常见报错对照

| 报错 | 原因 | 处理 |
|---|---|---|
| `Could NOT find OpenCV` | 没装 OpenCV 开发包 | `sudo apt install libopencv-dev` |
| `fatal error: greet.h: No such file` | 头文件目录没配 | 检查 `target_include_directories` |
| `undefined reference to greet(...)` | 实现文件没参与编译 | 检查 `src/greet.cpp` 是否在 `add_executable` 里 |
| 改了 `CMakeLists.txt` 不生效 | 配置没重跑 | 重新执行 `cmake -B build -S .` |

## 不用 CMake 时的等价命令

```bash
g++ src/main.cpp src/greet.cpp -o demo -Iinclude $(pkg-config --cflags --libs opencv4)
```

`pkg-config --cflags --libs opencv4` 会展开成 `-I/usr/include/opencv4 -lopencv_core ...`，补全头文件路径和链接库。文件一多这条命令就会失控，所以还是用 CMake。

## 为什么单独建 build 目录

这叫 out-of-source build：中间文件全部隔离在 `build/` 里，源码目录保持干净。想重新构建，`rm -rf build` 即可，不会误删源码。
