/**
 * constants.h - 公共常量定义
 *
 * 测试场景：公共头文件，被多个模块通过相对路径引用
 */

#ifndef COMMON_CONSTANTS_H
#define COMMON_CONSTANTS_H

#include <cstddef>
#include <cstdint>

namespace mylib {
namespace constants {

// 版本信息
constexpr int VERSION_MAJOR = 1;
constexpr int VERSION_MINOR = 0;
constexpr int VERSION_PATCH = 0;

// 缓冲区大小
constexpr size_t DEFAULT_BUFFER_SIZE = 4096;
constexpr size_t MAX_BUFFER_SIZE = 1024 * 1024;  // 1MB
constexpr size_t MIN_BUFFER_SIZE = 64;

// 超时设置（毫秒）
constexpr uint32_t DEFAULT_TIMEOUT_MS = 5000;
constexpr uint32_t MAX_TIMEOUT_MS = 60000;
constexpr uint32_t MIN_TIMEOUT_MS = 100;

// 网络相关
constexpr int DEFAULT_PORT = 8080;
constexpr int MAX_CONNECTIONS = 1000;
constexpr size_t MAX_PACKET_SIZE = 65535;

// 数据库相关
constexpr int MAX_QUERY_LENGTH = 10000;
constexpr int DEFAULT_PAGE_SIZE = 100;

// 日志相关
constexpr size_t MAX_LOG_MESSAGE_LENGTH = 1024;
constexpr int MAX_LOG_FILES = 10;

}  // namespace constants
}  // namespace mylib

#endif  // COMMON_CONSTANTS_H
