#include "rle_packer.h"
#include <cstring>
#include <iostream>
#include <algorithm>
#include <cstdint>
#include <vector>

// 压缩文件
bool RLEPacker::compress(const std::string& input_path, const std::string& output_path, bool verify) {
    // 读取输入文件
    std::vector<uint8_t> input_data = read_file(input_path);
    if (input_data.empty()) {
        std::cerr << "错误：无法读取输入文件 " << input_path << std::endl;
        return false;
    }
    
    // 编码数据
    std::vector<uint8_t> encoded_data = encode(input_data);
    
    // 生成文件头
    RLEHeader header;
    strcpy(header.magic, "RLE\0");
    header.file_size = input_data.size();
    
    // 合并文件头和编码数据
    std::vector<uint8_t> output_data;
    output_data.insert(output_data.end(), reinterpret_cast<uint8_t*>(&header), 
                       reinterpret_cast<uint8_t*>(&header) + sizeof(RLEHeader));
    output_data.insert(output_data.end(), encoded_data.begin(), encoded_data.end());
    
    // 写入输出文件
    if (!write_file(output_path, output_data)) {
        std::cerr << "错误：无法写入输出文件 " << output_path << std::endl;
        return false;
    }
    
    // 验证压缩结果
    if (verify) {
        std::cout << "正在验证压缩结果..." << std::endl;
        
        // 在内存中模拟解压
        std::vector<uint8_t> decoded_data = decode(encoded_data, input_data.size());
        
        // 比较原始数据和解压后的数据
        if (decoded_data == input_data) {
            std::cout << "验证成功：数据未丢失" << std::endl;
        } else {
            std::cerr << "验证失败：数据不匹配" << std::endl;
            return false;
        }
    }
    
    // 输出压缩统计信息
    std::cout << "压缩完成！" << std::endl;
    std::cout << "原始大小：" << input_data.size() << " 字节" << std::endl;
    std::cout << "压缩后大小：" << output_data.size() << " 字节" << std::endl;
    std::cout << "压缩比率：" << (1.0 - static_cast<double>(output_data.size()) / input_data.size()) * 100 << "%" << std::endl;
    
    return true;
}

// 解压文件
bool RLEPacker::decompress(const std::string& input_path, const std::string& output_path) {
    // 读取输入文件
    std::vector<uint8_t> input_data = read_file(input_path);
    if (input_data.empty()) {
        std::cerr << "错误：无法读取输入文件 " << input_path << std::endl;
        return false;
    }
    
    // 检查文件头
    if (input_data.size() < sizeof(RLEHeader)) {
        std::cerr << "错误：无效的RLE文件 - 文件太小" << std::endl;
        return false;
    }
    
    RLEHeader header;
    memcpy(&header, input_data.data(), sizeof(RLEHeader));
    
    if (strcmp(header.magic, "RLE\0") != 0) {
        std::cerr << "错误：无效的RLE文件 - 魔数不匹配" << std::endl;
        return false;
    }
    
    // 提取编码数据
    std::vector<uint8_t> encoded_data(input_data.begin() + sizeof(RLEHeader), input_data.end());
    
    // 解码数据
    std::vector<uint8_t> decoded_data = decode(encoded_data, header.file_size);
    if (decoded_data.size() != header.file_size) {
        std::cerr << "错误：解码失败 - 数据大小不匹配" << std::endl;
        return false;
    }
    
    // 写入输出文件
    if (!write_file(output_path, decoded_data)) {
        std::cerr << "错误：无法写入输出文件 " << output_path << std::endl;
        return false;
    }
    
    // 输出解压统计信息
    std::cout << "解压完成！" << std::endl;
    std::cout << "原始大小：" << header.file_size << " 字节" << std::endl;
    std::cout << "解压后大小：" << decoded_data.size() << " 字节" << std::endl;
    
    return true;
}

// PackBits混合编码
std::vector<uint8_t> RLEPacker::encode(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> encoded;
    size_t n = data.size();
    size_t i = 0;
    
    while (i < n) {
        // 寻找重复序列
        size_t run_length = 1;
        while (run_length < 128 && i + run_length < n && data[i] == data[i + run_length]) {
            run_length++;
        }
        
        if (run_length >= 2) {
            // 生成运行包：控制字节 = -(run_length - 1)，后跟重复字节
            uint8_t control_byte = 0 - (run_length - 1);
            encoded.push_back(control_byte);
            encoded.push_back(data[i]);
            i += run_length;
        } else {
            // 寻找非重复序列
            size_t literal_length = 1;
            while (literal_length < 128 && i + literal_length < n) {
                // 检查下一个字节是否与当前字节重复
                if (literal_length == 1) {
                    if (i + literal_length < n && data[i] == data[i + literal_length]) {
                        break;
                    }
                } else {
                    if (data[i + literal_length - 1] == data[i + literal_length]) {
                        break;
                    }
                }
                literal_length++;
            }
            
            // 生成字面量包：控制字节 = literal_length - 1，后跟literal_length个字节
            uint8_t control_byte = literal_length - 1;
            encoded.push_back(control_byte);
            encoded.insert(encoded.end(), data.begin() + i, data.begin() + i + literal_length);
            i += literal_length;
        }
    }
    
    return encoded;
}

// PackBits解码
std::vector<uint8_t> RLEPacker::decode(const std::vector<uint8_t>& data, uint64_t original_size) {
    std::vector<uint8_t> decoded;
    decoded.reserve(original_size);
    
    size_t n = data.size();
    size_t i = 0;
    
    while (i < n && decoded.size() < original_size) {
        uint8_t control_byte = data[i];
        i++;
        
        if (control_byte <= 127) {
            // 字面量包：复制control_byte + 1个字节
            size_t literal_length = control_byte + 1;
            if (i + literal_length > n) {
                std::cerr << "错误：解码失败 - 字面量包数据不足" << std::endl;
                break;
            }
            
            decoded.insert(decoded.end(), data.begin() + i, data.begin() + i + literal_length);
            i += literal_length;
        } else {
            // 运行包：重复129 - control_byte次下一个字节
            size_t run_length = 129 - control_byte;
            if (i >= n) {
                std::cerr << "错误：解码失败 - 运行包数据不足" << std::endl;
                break;
            }
            
            uint8_t byte = data[i];
            i++;
            
            decoded.insert(decoded.end(), run_length, byte);
        }
    }
    
    return decoded;
}

// 从文件读取数据到缓冲区
std::vector<uint8_t> RLEPacker::read_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return {};
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> buffer(size);
    if (file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        return buffer;
    }
    
    return {};
}

// 将缓冲区数据写入文件
bool RLEPacker::write_file(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    if (file.write(reinterpret_cast<const char*>(data.data()), data.size())) {
        return true;
    }
    
    return false;
}
