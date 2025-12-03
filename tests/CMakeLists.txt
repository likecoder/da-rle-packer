# 测试程序
add_executable(test_rle_packer test_rle_packer.cpp)

# 链接库
target_link_libraries(test_rle_packer PRIVATE rle_packer_lib)

# 添加测试
add_test(NAME test_rle_packer COMMAND test_rle_packer)

# 安装测试程序（可选）
install(TARGETS test_rle_packer DESTINATION bin/tests)
