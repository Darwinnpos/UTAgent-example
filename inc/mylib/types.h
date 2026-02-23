/**
 * types.h - 公开类型定义
 *
 * 测试场景：公开API头文件，被同目录的 api.h 引用
 */

#ifndef MYLIB_TYPES_H
#define MYLIB_TYPES_H

#include <cstdint>
#include <functional>
#include <string>
#include <memory>

namespace mylib {

// ============== 错误码 ==============

enum class ErrorCode : int {
    Success = 0,
    InvalidArgument = -1,
    NotFound = -2,
    AlreadyExists = -3,
    PermissionDenied = -4,
    Timeout = -5,
    ConnectionFailed = -6,
    IoError = -7,
    OutOfMemory = -8,
    NotInitialized = -9,
    InternalError = -100
};

// 错误码转字符串
inline const char* errorCodeToString(ErrorCode code) {
    switch (code) {
        case ErrorCode::Success: return "Success";
        case ErrorCode::InvalidArgument: return "Invalid argument";
        case ErrorCode::NotFound: return "Not found";
        case ErrorCode::AlreadyExists: return "Already exists";
        case ErrorCode::PermissionDenied: return "Permission denied";
        case ErrorCode::Timeout: return "Timeout";
        case ErrorCode::ConnectionFailed: return "Connection failed";
        case ErrorCode::IoError: return "I/O error";
        case ErrorCode::OutOfMemory: return "Out of memory";
        case ErrorCode::NotInitialized: return "Not initialized";
        case ErrorCode::InternalError: return "Internal error";
        default: return "Unknown error";
    }
}

// ============== 日志级别 ==============

enum class LogLevel : int {
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warning = 3,
    Error = 4,
    Fatal = 5
};

// ============== 配置结构体 ==============

struct Config {
    std::string host = "localhost";
    int port = 8080;
    uint32_t timeout_ms = 5000;
    size_t buffer_size = 4096;
    LogLevel log_level = LogLevel::Info;
    bool enable_ssl = false;
    int max_retries = 3;
};

// ============== 回调类型 ==============

using ErrorCallback = std::function<void(ErrorCode, const std::string&)>;
using DataCallback = std::function<void(const void*, size_t)>;
using ConnectionCallback = std::function<void(int connection_id)>;
using LogCallback = std::function<void(LogLevel, const std::string&)>;

// ============== 结果类型 ==============

template<typename T>
struct Result {
    ErrorCode error;
    T value;
    std::string message;

    bool isSuccess() const { return error == ErrorCode::Success; }
    bool isError() const { return error != ErrorCode::Success; }

    static Result success(T val) {
        return Result{ErrorCode::Success, std::move(val), ""};
    }

    static Result failure(ErrorCode err, const std::string& msg = "") {
        return Result{err, T{}, msg};
    }
};

// 无值结果特化
template<>
struct Result<void> {
    ErrorCode error;
    std::string message;

    bool isSuccess() const { return error == ErrorCode::Success; }
    bool isError() const { return error != ErrorCode::Success; }

    static Result success() {
        return Result{ErrorCode::Success, ""};
    }

    static Result failure(ErrorCode err, const std::string& msg = "") {
        return Result{err, msg};
    }
};

// ============== 前向声明（用于 pimpl） ==============

class Engine;
class Connection;
class Database;

}  // namespace mylib

#endif  // MYLIB_TYPES_H
