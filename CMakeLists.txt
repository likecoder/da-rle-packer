cmake_minimum_required(VERSION 3.10)

# 项目名称
project(rle-packer VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 优化选项
if(MSVC)
    # Visual Studio编译器选项
    add_compile_options(/O2 /W4 /EHsc)
else()
    # GCC/Clang编译器选项
    add_compile_options(-O3 -Wall -Wextra -pedantic)
endif()

# 包含目录
include_directories(include)

# 源文件
set(SOURCES
    src/rle_packer.cpp
    src/main.cpp
)

# 创建静态库
add_library(rle_packer_lib STATIC src/rle_packer.cpp)

# 创建可执行文件
add_executable(rle-packer src/main.cpp)

# 链接库
target_link_libraries(rle-packer PRIVATE rle_packer_lib)

# 安装目标
install(TARGETS rle-packer DESTINATION bin)
install(TARGETS rle_packer_lib DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)

# 测试目标
enable_testing()

# 添加测试子目录
add_subdirectory(tests)

# 添加命令行测试
add_test(NAME test_command_line_compression
         COMMAND rle-packer -c ${CMAKE_SOURCE_DIR}/README.md ${CMAKE_BINARY_DIR}/README.md.rle)

add_test(NAME test_command_line_decompression
         COMMAND rle-packer -d ${CMAKE_BINARY_DIR}/README.md.rle ${CMAKE_BINARY_DIR}/README.md.decompressed)

add_test(NAME test_command_line_verification
         COMMAND rle-packer -cv ${CMAKE_SOURCE_DIR}/README.md ${CMAKE_BINARY_DIR}/README.md.rle.verified)
