#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <iomanip>

// 魔数标识
const uint32_t MAGIC_NUMBER = 0x524C4550; // "RLEP"

// 文件头结构
struct FileHeader {
    uint32_t magic;        // 魔数
    uint64_t original_size; // 原始文件大小
};

// 解压到内存函数
std::vector<uint8_t> decompressFileToMemory(const std::string& inputPath) {
    std::ifstream inputFile(inputPath, std::ios::binary | std::ios::ate);
    if (!inputFile.is_open()) {
        throw std::runtime_error("无法打开输入文件: " + inputPath);
    }

    uint64_t fileSize = inputFile.tellg();
    inputFile.seekg(0);

    FileHeader header;
    inputFile.read(reinterpret_cast<char*>(&header), sizeof(header));

    if (header.magic != MAGIC_NUMBER) {
        throw std::runtime_error("无效的压缩文件格式: 魔数不匹配");
    }

    std::vector<uint8_t> compressedData(fileSize - sizeof(header));
    inputFile.read(reinterpret_cast<char*>(compressedData.data()), compressedData.size());
    inputFile.close();

    std::vector<uint8_t> outputBuffer;
    outputBuffer.reserve(header.original_size);

    size_t i = 0;
    while (i < compressedData.size()) {
        uint8_t controlByte = compressedData[i++];

        if (controlByte & 0x80) {
            // 运行包
            size_t runLength = (controlByte & 0x7F) + 1;
            if (i >= compressedData.size()) {
                throw std::runtime_error("压缩文件损坏: 运行包数据不完整");
            }
            uint8_t dataByte = compressedData[i++];
            outputBuffer.insert(outputBuffer.end(), runLength, dataByte);
        } else {
            // 字面量包
            size_t literalLength = controlByte + 1;
            if (i + literalLength > compressedData.size()) {
                throw std::runtime_error("压缩文件损坏: 字面量包数据不完整");
            }
            outputBuffer.insert(outputBuffer.end(), 
                               compressedData.begin() + i, 
                               compressedData.begin() + i + literalLength);
            i += literalLength;
        }
    }

    if (outputBuffer.size() != header.original_size) {
        throw std::runtime_error("解压失败: 输出大小与原始大小不匹配");
    }

    return outputBuffer;
}

// 压缩函数
void compressFile(const std::string& inputPath, const std::string& outputPath, bool verify = false) {
    std::ifstream inputFile(inputPath, std::ios::binary | std::ios::ate);
    if (!inputFile.is_open()) {
        throw std::runtime_error("无法打开输入文件: " + inputPath);
    }

    uint64_t originalSize = inputFile.tellg();
    inputFile.seekg(0);

    std::vector<uint8_t> inputBuffer(originalSize);
    inputFile.read(reinterpret_cast<char*>(inputBuffer.data()), originalSize);
    inputFile.close();

    std::vector<uint8_t> outputBuffer;
    size_t i = 0;

    while (i < originalSize) {
        uint8_t currentByte = inputBuffer[i];
        size_t runLength = 1;

        // 查找连续重复的字节
        while (i + runLength < originalSize && 
               inputBuffer[i + runLength] == currentByte && 
               runLength < 128) {
            runLength++;
        }

        // 查找不重复的字节序列
        size_t literalLength = 1;
        while (i + literalLength < originalSize && 
               (inputBuffer[i + literalLength] != currentByte || runLength == 1) && 
               literalLength < 128) {
            literalLength++;
        }

        // 选择更优的编码方式
        if (runLength > 2 || (runLength == 2 && literalLength <= 2)) {
            // 使用运行包
            uint8_t controlByte = 0x80 | (runLength - 1);
            outputBuffer.push_back(controlByte);
            outputBuffer.push_back(currentByte);
            i += runLength;
        } else {
            // 使用字面量包
            uint8_t controlByte = literalLength - 1;
            outputBuffer.push_back(controlByte);
            outputBuffer.insert(outputBuffer.end(), 
                               inputBuffer.begin() + i, 
                               inputBuffer.begin() + i + literalLength);
            i += literalLength;
        }
    }

    // 写入文件头
    FileHeader header;
    header.magic = MAGIC_NUMBER;
    header.original_size = originalSize;

    std::ofstream outputFile(outputPath, std::ios::binary);
    if (!outputFile.is_open()) {
        throw std::runtime_error("无法打开输出文件: " + outputPath);
    }

    outputFile.write(reinterpret_cast<const char*>(&header), sizeof(header));
    outputFile.write(reinterpret_cast<const char*>(outputBuffer.data()), outputBuffer.size());
    outputFile.close();

    uint64_t compressedSize = sizeof(header) + outputBuffer.size();
    double compressionRatio = (1.0 - static_cast<double>(compressedSize) / originalSize) * 100;

    std::cout << "压缩完成!" << std::endl;
    std::cout << "原始大小: " << originalSize << " 字节" << std::endl;
    std::cout << "压缩后大小: " << compressedSize << " 字节" << std::endl;
    std::cout << "压缩比率: " << std::fixed << std::setprecision(2) << compressionRatio << "%" << std::endl;

    // 验证压缩数据
    if (verify) {
        std::cout << "正在验证压缩数据..." << std::endl;
        std::vector<uint8_t> decompressedData = decompressFileToMemory(outputPath);
        if (decompressedData == inputBuffer) {
            std::cout << "验证通过: 数据完整无损!" << std::endl;
        } else {
            throw std::runtime_error("验证失败: 数据在压缩过程中丢失!");
        }
    }
}

// 解压函数
void decompressFile(const std::string& inputPath, const std::string& outputPath) {
    std::vector<uint8_t> decompressedData = decompressFileToMemory(inputPath);

    std::ofstream outputFile(outputPath, std::ios::binary);
    if (!outputFile.is_open()) {
        throw std::runtime_error("无法打开输出文件: " + outputPath);
    }

    outputFile.write(reinterpret_cast<const char*>(decompressedData.data()), decompressedData.size());
    outputFile.close();

    std::cout << "解压完成!" << std::endl;
    std::cout << "解压后大小: " << decompressedData.size() << " 字节" << std::endl;
}

// 显示帮助信息
void showHelp() {
    std::cout << "RLE Packer - 高效的文件压缩与解压工具" << std::endl;
    std::cout << "用法: rle_packer [选项] 输入文件 输出文件" << std::endl;
    std::cout << std::endl;
    std::cout << "选项:" << std::endl;
    std::cout << "  -c, --compress   压缩文件" << std::endl;
    std::cout << "  -d, --decompress 解压文件" << std::endl;
    std::cout << "  -v, --verify     压缩后验证数据完整性" << std::endl;
    std::cout << "  -h, --help       显示此帮助信息" << std::endl;
    std::cout << std::endl;
    std::cout << "示例:" << std::endl;
    std::cout << "  rle_packer -c input.bin output.rle" << std::endl;
    std::cout << "  rle_packer -d input.rle output.bin" << std::endl;
    std::cout << "  rle_packer -c -v input.jpg output.rle" << std::endl;
}

int main(int argc, char* argv[]) {
    try {
        bool compressMode = false;
        bool decompressMode = false;
        bool verify = false;
        std::string inputPath;
        std::string outputPath;

        // 解析命令行参数
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "-c" || arg == "--compress") {
                compressMode = true;
            } else if (arg == "-d" || arg == "--decompress") {
                decompressMode = true;
            } else if (arg == "-v" || arg == "--verify") {
                verify = true;
            } else if (arg == "-h" || arg == "--help") {
                showHelp();
                return 0;
            } else if (inputPath.empty()) {
                inputPath = arg;
            } else if (outputPath.empty()) {
                outputPath = arg;
            } else {
                std::cerr << "错误: 未知参数: " << arg << std::endl;
                showHelp();
                return 1;
            }
        }

        if ((compressMode && decompressMode) || (!compressMode && !decompressMode)) {
            std::cerr << "错误: 必须指定压缩(-c)或解压(-d)模式" << std::endl;
            showHelp();
            return 1;
        }

        if (inputPath.empty() || outputPath.empty()) {
            std::cerr << "错误: 必须指定输入文件和输出文件" << std::endl;
            showHelp();
            return 1;
        }

        if (compressMode) {
            compressFile(inputPath, outputPath, verify);
        } else {
            decompressFile(inputPath, outputPath);
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
}