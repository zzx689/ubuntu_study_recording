cmake_minimum_required(VERSION 3.16)
project(cmake_practice VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 导出编译数据库，供 VS Code / clangd 等工具读取真实编译参数
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)

add_executable(demo
    src/main.cpp
    src/greet.cpp
)

target_include_directories(demo PRIVATE include)
target_link_libraries(demo PRIVATE ${OpenCV_LIBS})
