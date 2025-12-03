#include "rle_packer.h"
#include <iostream>
#include <string>
#include <cstdlib>

using namespace rle_packer;

void print_help() {
    std::cout << "RLE文件压缩与解压工具\n";
    std::cout << "使用方法:\n";
    std::cout << "  rle-packer [选项] <输入文件> <输出文件>\n";
    std::cout << "\n";
    std::cout << "选项:\n";
    std::cout << "  -c, --compress    压缩文件 (默认)\n";
    std::cout << "  -d, --decompress  解压文件\n";
    std::cout << "  -v, --verify      验证压缩/解压结果\n";
    std::cout << "  -b, --buffer      设置缓冲区大小 (单位: MB, 默认: 1MB)\n";
    std::cout << "  -h, --help        显示帮助信息\n";
    std::cout << "\n";
    std::cout << "示例:\n";
    std::cout << "  rle-packer -c input.txt output.rle  # 压缩文件\n";
    std::cout << "  rle-packer -d input.rle output.txt  # 解压文件\n";
    std::cout << "  rle-packer -cv input.jpg output.rle # 压缩并验证\n";
    std::cout << "  rle-packer -dv input.rle output.jpg # 解压并验证\n";
    std::cout << "  rle-packer -b 4 input.bin output.rle # 使用4MB缓冲区压缩\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_help();
        return EXIT_FAILURE;
    }

    bool compress_mode = true;
    bool verify = false;
    size_t buffer_size = 1024 * 1024; // 1MB
    std::string input_file;
    std::string output_file;

    // 解析命令行参数
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            print_help();
            return EXIT_SUCCESS;
        } else if (arg == "-c" || arg == "--compress") {
            compress_mode = true;
        } else if (arg == "-d" || arg == "--decompress") {
            compress_mode = false;
        } else if (arg == "-v" || arg == "--verify") {
            verify = true;
        } else if (arg == "-b" || arg == "--buffer") {
            if (i + 1 < argc) {
                try {
                    size_t mb = std::stoull(argv[++i]);
                    buffer_size = mb * 1024 * 1024;
                } catch (...) {
                    std::cerr << "错误: 无效的缓冲区大小\n";
                    return EXIT_FAILURE;
                }
            } else {
                std::cerr << "错误: -b选项需要指定缓冲区大小\n";
                return EXIT_FAILURE;
            }
        } else if (input_file.empty()) {
            input_file = arg;
        } else if (output_file.empty()) {
            output_file = arg;
        } else {
            std::cerr << "错误: 多余的参数: " << arg << std::endl;
            print_help();
            return EXIT_FAILURE;
        }
    }

    // 检查输入输出文件
    if (input_file.empty() || output_file.empty()) {
        std::cerr << "错误: 必须指定输入文件和输出文件\n";
        print_help();
        return EXIT_FAILURE;
    }

    try {
        CompressionParams params;
        params.buffer_size = buffer_size;
        params.verify = verify;

        CompressionResult result;

        if (compress_mode) {
            std::cout << "正在压缩文件...\n";
            result = compress_file(input_file, output_file, params);
            std::cout << "压缩完成!\n";
        } else {
            std::cout << "正在解压文件...\n";
            result = decompress_file(input_file, output_file, params);
            std::cout << "解压完成!\n";
        }

        // 输出统计信息
        std::cout << "\n统计信息:\n";
        std::cout << "原始大小: " << result.original_size << " 字节\n";
        std::cout << "压缩后大小: " << result.packed_size << " 字节\n";
        std::cout << "压缩比率: " << result.compression_ratio << "%\n";
        if (verify) {
            std::cout << "验证结果: " << (result.verification_passed ? "通过" : "失败") << "\n";
        }

        return EXIT_SUCCESS;

    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}
