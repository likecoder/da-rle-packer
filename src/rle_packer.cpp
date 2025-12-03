#include "rle_packer.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <stdexcept>

namespace rle_packer {

// 读取文件到缓冲区
std::vector<uint8_t> read_file(const std::string& file_path, size_t buffer_size) {
    std::ifstream file(file_path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件: " + file_path);
    }

    std::streamsize file_size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(file_size);
    size_t bytes_read = 0;

    while (bytes_read < file_size) {
        size_t bytes_to_read = std::min(buffer_size, static_cast<size_t>(file_size - bytes_read));
        file.read(reinterpret_cast<char*>(&buffer[bytes_read]), bytes_to_read);
        bytes_read += bytes_to_read;
    }

    if (!file) {
        throw std::runtime_error("文件读取失败: " + file_path);
    }

    return buffer;
}

// 写入缓冲区到文件
void write_file(const std::string& file_path, const std::vector<uint8_t>& buffer, size_t buffer_size) {
    std::ofstream file(file_path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件: " + file_path);
    }

    size_t bytes_written = 0;
    size_t file_size = buffer.size();

    while (bytes_written < file_size) {
        size_t bytes_to_write = std::min(buffer_size, file_size - bytes_written);
        file.write(reinterpret_cast<const char*>(&buffer[bytes_written]), bytes_to_write);
        bytes_written += bytes_to_write;
    }

    if (!file) {
        throw std::runtime_error("文件写入失败: " + file_path);
    }
}

// PackBits压缩算法
std::vector<uint8_t> pack_bits_compress(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> result;
    size_t i = 0;
    size_t n = data.size();

    while (i < n) {
        // 字面量包: 寻找最长的非重复序列
        size_t literal_length = 1;
        while (i + literal_length < n && literal_length < 128) {
            // 检查接下来的两个字符是否相同
            if (i + literal_length + 1 < n && data[i + literal_length] == data[i + literal_length + 1]) {
                // 找到重复序列，停止字面量包
                break;
            }
            literal_length++;
        }

        // 检查是否有足够的重复序列
        size_t run_length = 1;
        while (i + run_length < n && run_length < 128 && data[i] == data[i + run_length]) {
            run_length++;
        }

        // 选择更高效的编码方式
        if (run_length >= 3 && run_length > literal_length) {
            // 运行包: 控制字节 = 257 - run_length
            uint8_t control_byte = 257 - run_length;
            result.push_back(control_byte);
            result.push_back(data[i]);
            i += run_length;
        } else {
            // 字面量包: 控制字节 = literal_length - 1
            uint8_t control_byte = literal_length - 1;
            result.push_back(control_byte);
            result.insert(result.end(), data.begin() + i, data.begin() + i + literal_length);
            i += literal_length;
        }
    }

    return result;
}

// PackBits解压算法
std::vector<uint8_t> pack_bits_decompress(const std::vector<uint8_t>& data, uint64_t original_size) {
    std::vector<uint8_t> result;
    result.reserve(original_size);
    size_t i = 0;
    size_t n = data.size();

    while (i < n) {
        uint8_t control_byte = data[i++];

        if (control_byte < 128) {
            // 字面量包: 复制接下来的(control_byte + 1)个字节
            size_t literal_length = control_byte + 1;
            if (i + literal_length > n) {
                throw std::runtime_error("压缩数据损坏: 字面量包长度不足");
            }
            result.insert(result.end(), data.begin() + i, data.begin() + i + literal_length);
            i += literal_length;
        } else {
            // 运行包: 重复接下来的1个字节(257 - control_byte)次
            size_t run_length = 257 - control_byte;
            if (i >= n) {
                throw std::runtime_error("压缩数据损坏: 运行包缺少数据字节");
            }
            uint8_t value = data[i++];
            result.insert(result.end(), run_length, value);
        }
    }

    if (result.size() != original_size) {
        throw std::runtime_error("解压数据大小不匹配: 预期" + std::to_string(original_size) + ", 实际" + std::to_string(result.size()));
    }

    return result;
}

// 验证数据完整性
bool verify_data(const std::vector<uint8_t>& original, const std::vector<uint8_t>& decompressed) {
    if (original.size() != decompressed.size()) {
        return false;
    }
    return std::equal(original.begin(), original.end(), decompressed.begin());
}

CompressionResult compress_file(const std::string& input_file, const std::string& output_file, const CompressionParams& params) {
    CompressionResult result;

    try {
        // 读取原始文件
        std::vector<uint8_t> original_data = read_file(input_file, params.buffer_size);
        result.original_size = original_data.size();

        // 压缩数据
        std::vector<uint8_t> compressed_data = pack_bits_compress(original_data);
        result.packed_size = compressed_data.size();
        result.compression_ratio = (result.original_size > 0) ? (static_cast<double>(result.packed_size) / result.original_size) * 100 : 0;

        // 验证压缩结果
        if (params.verify) {
            std::vector<uint8_t> decompressed_data = pack_bits_decompress(compressed_data, result.original_size);
            result.verification_passed = verify_data(original_data, decompressed_data);
            if (!result.verification_passed) {
                throw std::runtime_error("压缩验证失败: 数据损坏");
            }
        }

        // 写入文件头和压缩数据
        FileHeader header;
        header.magic = MAGIC_NUMBER;
        header.original_size = result.original_size;
        header.packed_size = result.packed_size;

        std::vector<uint8_t> output_buffer;
        output_buffer.insert(output_buffer.end(), reinterpret_cast<const uint8_t*>(&header), 
                           reinterpret_cast<const uint8_t*>(&header) + sizeof(FileHeader));
        output_buffer.insert(output_buffer.end(), compressed_data.begin(), compressed_data.end());

        write_file(output_file, output_buffer, params.buffer_size);

    } catch (const std::exception& e) {
        throw std::runtime_error("压缩失败: " + std::string(e.what()));
    }

    return result;
}

CompressionResult decompress_file(const std::string& input_file, const std::string& output_file, const CompressionParams& params) {
    CompressionResult result;

    try {
        // 读取压缩文件
        std::vector<uint8_t> input_data = read_file(input_file, params.buffer_size);

        // 检查文件头
        if (input_data.size() < sizeof(FileHeader)) {
            throw std::runtime_error("压缩文件损坏: 文件头不完整");
        }

        FileHeader header;
        std::copy(input_data.begin(), input_data.begin() + sizeof(FileHeader), reinterpret_cast<uint8_t*>(&header));

        if (header.magic != MAGIC_NUMBER) {
            throw std::runtime_error("不是有效的RLE压缩文件");
        }

        result.original_size = header.original_size;
        result.packed_size = header.packed_size;
        result.compression_ratio = (result.original_size > 0) ? (static_cast<double>(result.packed_size) / result.original_size) * 100 : 0;

        // 解压数据
        std::vector<uint8_t> compressed_data(input_data.begin() + sizeof(FileHeader), input_data.end());
        std::vector<uint8_t> decompressed_data = pack_bits_decompress(compressed_data, header.original_size);

        // 验证解压结果
        if (params.verify) {
            // 重新压缩验证
            std::vector<uint8_t> recompressed_data = pack_bits_compress(decompressed_data);
            result.verification_passed = verify_data(compressed_data, recompressed_data);
            if (!result.verification_passed) {
                throw std::runtime_error("解压验证失败: 数据损坏");
            }
        }

        // 写入解压后的文件
        write_file(output_file, decompressed_data, params.buffer_size);

    } catch (const std::exception& e) {
        throw std::runtime_error("解压失败: " + std::string(e.what()));
    }

    return result;
}

} // namespace rle_packer