#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>

// 自定义文件头结构
struct RLEHeader {
    char magic[4];      // 魔数 "RLE\0"
    uint64_t file_size; // 原始文件大小
};

class RLEPacker {
public:
    // 压缩文件
    bool compress(const std::string& input_path, const std::string& output_path, bool verify = false);
    
    // 解压文件
    bool decompress(const std::string& input_path, const std::string& output_path);
    
private:
    // PackBits混合编码
    std::vector<uint8_t> encode(const std::vector<uint8_t>& data);
    
    // PackBits解码
    std::vector<uint8_t> decode(const std::vector<uint8_t>& data, uint64_t original_size);
    
    // 从文件读取数据到缓冲区
    std::vector<uint8_t> read_file(const std::string& path);
    
    // 将缓冲区数据写入文件
    bool write_file(const std::string& path, const std::vector<uint8_t>& data);
};
