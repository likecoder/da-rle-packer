#ifndef RLE_PACKER_H
#define RLE_PACKER_H

#include <cstdint>
#include <string>
#include <vector>

namespace rle_packer {

// 魔数定义
constexpr uint32_t MAGIC_NUMBER = 0x524C4550; // 'RLEP'

// 文件头结构
struct FileHeader {
    uint32_t magic;       // 魔数
    uint64_t original_size; // 原始文件大小
    uint64_t packed_size;   // 压缩后大小
};

// 压缩参数
struct CompressionParams {
    size_t buffer_size = 1024 * 1024; // 1MB缓冲区
    bool verify = false;               // 是否验证压缩结果
};

// 压缩结果
struct CompressionResult {
    uint64_t original_size;  // 原始大小
    uint64_t packed_size;    // 压缩后大小
    double compression_ratio; // 压缩比率
    bool verification_passed; // 验证是否通过
};

/**
 * 压缩文件
 * @param input_file 输入文件路径
 * @param output_file 输出文件路径
 * @param params 压缩参数
 * @return 压缩结果
 */
CompressionResult compress_file(const std::string& input_file, const std::string& output_file, const CompressionParams& params = CompressionParams());

/**
 * 解压文件
 * @param input_file 输入文件路径
 * @param output_file 输出文件路径
 * @param params 压缩参数
 * @return 解压结果
 */
CompressionResult decompress_file(const std::string& input_file, const std::string& output_file, const CompressionParams& params = CompressionParams());

} // namespace rle_packer

#endif // RLE_PACKER_H