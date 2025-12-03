#include "rle_packer.h"
#include <iostream>
#include <string>

// 显示帮助信息
void show_help() {
    std::cout << "RLE文件压缩与解压工具" << std::endl;
    std::cout << "使用方法：" << std::endl;
    std::cout << "  rle_packer -c <输入文件> <输出文件> [--verify]" << std::endl;
    std::cout << "  rle_packer -d <输入文件> <输出文件>" << std::endl;
    std::cout << "  rle_packer -h" << std::endl;
    std::cout << std::endl;
    std::cout << "选项：" << std::endl;
    std::cout << "  -c, --compress   压缩文件" << std::endl;
    std::cout << "  -d, --decompress 解压文件" << std::endl;
    std::cout << "  -h, --help       显示帮助信息" << std::endl;
    std::cout << "  --verify          验证压缩结果（压缩时可选）" << std::endl;
    std::cout << std::endl;
    std::cout << "示例：" << std::endl;
    std::cout << "  压缩文件：rle_packer -c input.bin output.rle" << std::endl;
    std::cout << "  压缩并验证：rle_packer -c input.bin output.rle --verify" << std::endl;
    std::cout << "  解压文件：rle_packer -d input.rle output.bin" << std::endl;
}

int main(int argc, char* argv[]) {
    // 检查参数数量
    if (argc < 2) {
        show_help();
        return 1;
    }
    
    std::string option = argv[1];
    RLEPacker packer;
    
    if (option == "-c" || option == "--compress") {
        // 压缩操作
        if (argc < 4) {
            std::cerr << "错误：压缩操作需要输入文件和输出文件参数" << std::endl;
            show_help();
            return 1;
        }
        
        std::string input_path = argv[2];
        std::string output_path = argv[3];
        bool verify = false;
        
        if (argc == 5 && std::string(argv[4]) == "--verify") {
            verify = true;
        }
        
        if (!packer.compress(input_path, output_path, verify)) {
            return 1;
        }
    } else if (option == "-d" || option == "--decompress") {
        // 解压操作
        if (argc < 4) {
            std::cerr << "错误：解压操作需要输入文件和输出文件参数" << std::endl;
            show_help();
            return 1;
        }
        
        std::string input_path = argv[2];
        std::string output_path = argv[3];
        
        if (!packer.decompress(input_path, output_path)) {
            return 1;
        }
    } else if (option == "-h" || option == "--help") {
        // 显示帮助信息
        show_help();
    } else {
        // 无效选项
        std::cerr << "错误：无效的选项 " << option << std::endl;
        show_help();
        return 1;
    }
    
    return 0;
}
