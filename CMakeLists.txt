cmake_minimum_required(VERSION 3.10)
project(rle_packer)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(rle_packer rle_packer.cpp)

# 优化编译选项
if(MSVC)
    # Visual Studio 优化选项
    target_compile_options(rle_packer PRIVATE /O2 /W4)
else()
    # GCC/Clang 优化选项
    target_compile_options(rle_packer PRIVATE -O3 -Wall -Wextra -pedantic)
endif()

# 安装目标
install(TARGETS rle_packer DESTINATION bin)