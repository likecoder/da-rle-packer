cmake_minimum_required(VERSION 3.10)
project(rle_packer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(rle_packer main.cpp rle_packer.cpp)

# 启用优化
if(MSVC)
    target_compile_options(rle_packer PRIVATE /O2)
else()
    target_compile_options(rle_packer PRIVATE -O2)
endif()
