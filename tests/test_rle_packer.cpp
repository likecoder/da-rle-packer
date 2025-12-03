#include "rle_packer.h"
#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
#include <fstream>

using namespace rle_packer;

// 测试基本压缩和解压功能
bool test_basic_compression() {
    std::cout << "测试基本压缩和解压功能...";

    // 创建测试数据
    std::vector<uint8_t> test_data = {
        'A', 'A', 'A', 'A', 'A',
        'B', 'B', 'B',
        'C', 'D', 'E', 'F', 'G',
        'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X'
    };

    try {
        // 创建临时文件
        const char* test_file = "test_basic.txt";
        const char* compressed_file = "test_basic.rle";
        const char* decompressed_file = "test_basic.decompressed";

        // 写入测试数据
        std::ofstream out(test_file, std::ios::binary);
        out.write(reinterpret_cast<const char*>(test_data.data()), test_data.size());
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证结果
        std::ifstream in(decompressed_file, std::ios::binary);
        std::vector<uint8_t> decompressed_data(test_data.size());
        in.read(reinterpret_cast<char*>(decompressed_data.data()), decompressed_data.size());
        in.close();

        // 删除临时文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (test_data == decompressed_data) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

// 测试空数据
bool test_empty_data() {
    std::cout << "测试空数据...";

    try {
        // 创建临时文件
        const char* test_file = "test_empty.txt";
        const char* compressed_file = "test_empty.rle";
        const char* decompressed_file = "test_empty.decompressed";

        // 创建空文件
        std::ofstream out(test_file, std::ios::binary);
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证结果
        std::ifstream in(decompressed_file, std::ios::binary);
        in.seekg(0, std::ios::end);
        size_t file_size = in.tellg();
        in.close();

        // 删除临时文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (file_size == 0) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

// 测试单一字节
bool test_single_byte() {
    std::cout << "测试单一字节...";

    try {
        // 创建测试数据
        std::vector<uint8_t> test_data = {0x42};

        // 创建临时文件
        const char* test_file = "test_single.txt";
        const char* compressed_file = "test_single.rle";
        const char* decompressed_file = "test_single.decompressed";

        // 写入测试数据
        std::ofstream out(test_file, std::ios::binary);
        out.write(reinterpret_cast<const char*>(test_data.data()), test_data.size());
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证结果
        std::ifstream in(decompressed_file, std::ios::binary);
        std::vector<uint8_t> decompressed_data(test_data.size());
        in.read(reinterpret_cast<char*>(decompressed_data.data()), decompressed_data.size());
        in.close();

        // 删除临时文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (test_data == decompressed_data) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

// 测试最大重复序列
bool test_max_run_length() {
    std::cout << "测试最大重复序列...";

    try {
        // 创建128个重复字节
        std::vector<uint8_t> test_data(128, 0x55);

        // 创建临时文件
        const char* test_file = "test_max_run.txt";
        const char* compressed_file = "test_max_run.rle";
        const char* decompressed_file = "test_max_run.decompressed";

        // 写入测试数据
        std::ofstream out(test_file, std::ios::binary);
        out.write(reinterpret_cast<const char*>(test_data.data()), test_data.size());
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证结果
        std::ifstream in(decompressed_file, std::ios::binary);
        std::vector<uint8_t> decompressed_data(test_data.size());
        in.read(reinterpret_cast<char*>(decompressed_data.data()), decompressed_data.size());
        in.close();

        // 删除临时文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (test_data == decompressed_data) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

// 测试最大字面量序列
bool test_max_literal_length() {
    std::cout << "测试最大字面量序列...";

    try {
        // 创建128个不同的字节
        std::vector<uint8_t> test_data;
        for (int i = 0; i < 128; i++) {
            test_data.push_back(static_cast<uint8_t>(i));
        }

        // 创建临时文件
        const char* test_file = "test_max_literal.txt";
        const char* compressed_file = "test_max_literal.rle";
        const char* decompressed_file = "test_max_literal.decompressed";

        // 写入测试数据
        std::ofstream out(test_file, std::ios::binary);
        out.write(reinterpret_cast<const char*>(test_data.data()), test_data.size());
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证结果
        std::ifstream in(decompressed_file, std::ios::binary);
        std::vector<uint8_t> decompressed_data(test_data.size());
        in.read(reinterpret_cast<char*>(decompressed_data.data()), decompressed_data.size());
        in.close();

        // 删除临时文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (test_data == decompressed_data) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

// 测试混合数据
bool test_mixed_data() {
    std::cout << "测试混合数据...";

    try {
        // 创建混合数据：重复序列和字面量序列交替
        std::vector<uint8_t> test_data;
        
        // 重复序列
        test_data.insert(test_data.end(), 10, 0x00);
        // 字面量序列
        for (int i = 1; i <= 20; i++) {
            test_data.push_back(static_cast<uint8_t>(i));
        }
        // 重复序列
        test_data.insert(test_data.end(), 15, 0xFF);
        // 字面量序列
        for (int i = 21; i <= 40; i++) {
            test_data.push_back(static_cast<uint8_t>(i));
        }
        // 重复序列
        test_data.insert(test_data.end(), 5, 0xAA);

        // 创建临时文件
        const char* test_file = "test_mixed.txt";
        const char* compressed_file = "test_mixed.rle";
        const char* decompressed_file = "test_mixed.decompressed";

        // 写入测试数据
        std::ofstream out(test_file, std::ios::binary);
        out.write(reinterpret_cast<const char*>(test_data.data()), test_data.size());
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证结果
        std::ifstream in(decompressed_file, std::ios::binary);
        std::vector<uint8_t> decompressed_data(test_data.size());
        in.read(reinterpret_cast<char*>(decompressed_data.data()), decompressed_data.size());
        in.close();

        // 删除临时文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (test_data == decompressed_data) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

// 测试文件压缩和解压
bool test_file_compression() {
    std::cout << "测试文件压缩和解压...";

    try {
        // 创建测试文件
        const char* test_file = "test_input.txt";
        const char* compressed_file = "test_compressed.rle";
        const char* decompressed_file = "test_decompressed.txt";

        // 写入测试数据
        std::ofstream out(test_file, std::ios::binary);
        if (!out) {
            std::cout << "失败: 无法创建测试文件" << std::endl;
            return false;
        }

        std::string test_content = "Hello, RLE Packer! This is a test file with both repeated and non-repeated data. ";
        test_content += std::string(20, 'A') + std::string(15, 'B') + std::string(10, 'C');
        test_content += " Testing compression and decompression...";
        
        out.write(test_content.c_str(), test_content.size());
        out.close();

        // 压缩文件
        CompressionParams params;
        params.verify = true;
        CompressionResult compress_result = compress_file(test_file, compressed_file, params);

        if (!compress_result.verification_passed) {
            std::cout << "失败: 压缩验证失败" << std::endl;
            return false;
        }

        // 解压文件
        CompressionResult decompress_result = decompress_file(compressed_file, decompressed_file, params);

        if (!decompress_result.verification_passed) {
            std::cout << "失败: 解压验证失败" << std::endl;
            return false;
        }

        // 验证文件内容
        std::ifstream in1(test_file, std::ios::binary);
        std::ifstream in2(decompressed_file, std::ios::binary);

        if (!in1 || !in2) {
            std::cout << "失败: 无法打开文件" << std::endl;
            return false;
        }

        std::string content1((std::istreambuf_iterator<char>(in1)), std::istreambuf_iterator<char>());
        std::string content2((std::istreambuf_iterator<char>(in2)), std::istreambuf_iterator<char>());

        in1.close();
        in2.close();

        // 删除测试文件
        std::remove(test_file);
        std::remove(compressed_file);
        std::remove(decompressed_file);

        if (content1 == content2) {
            std::cout << "通过\n";
            return true;
        } else {
            std::cout << "失败\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "失败: " << e.what() << std::endl;
        return false;
    }
}

int main() {
    std::cout << "开始RLE压缩工具测试...\n" << std::endl;

    int passed = 0;
    int total = 7;

    if (test_basic_compression()) passed++;
    if (test_empty_data()) passed++;
    if (test_single_byte()) passed++;
    if (test_max_run_length()) passed++;
    if (test_max_literal_length()) passed++;
    if (test_mixed_data()) passed++;
    if (test_file_compression()) passed++;

    std::cout << "\n测试完成: " << passed << "/" << total << " 个测试通过\n";

    return (passed == total) ? 0 : 1;
}
