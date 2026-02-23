/**
 * logger.cpp - 日志工具实现
 *
 * 测试场景：
 * - 同目录引用 logger.h
 * - 子目录引用 internal/buffer.h
 * - 公共目录引用 ../../common/constants.h
 */

#include "logger.h"                    // 同目录

#include "internal/buffer.h"           // 子目录内部实现

#include "../common/constants.h"    // 公共常量
#include "../common/macros.h"       // 公共宏

#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace mylib {

// ============== 单例实现 ==============

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

// ============== 构造/析构 ==============

Logger::Logger()
    : level_(LogLevel::Info)
    , console_enabled_(true) {
}

Logger::~Logger() {
    if (file_stream_.is_open()) {
        file_stream_.close();
    }
}

// ============== 配置方法 ==============

void Logger::setLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    level_ = level;
}

LogLevel Logger::getLevel() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return level_;
}

void Logger::setCallback(LogCallback callback) {
    std::lock_guard<std::mutex> lock(mutex_);
    callback_ = std::move(callback);
}

void Logger::setOutputFile(const std::string& filepath) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (file_stream_.is_open()) {
        file_stream_.close();
    }

    file_stream_.open(filepath, std::ios::out | std::ios::app);
}

void Logger::enableConsole(bool enable) {
    std::lock_guard<std::mutex> lock(mutex_);
    console_enabled_ = enable;
}

// ============== 日志记录方法 ==============

void Logger::log(LogLevel level, const std::string& message) {
    if (static_cast<int>(level) < static_cast<int>(level_)) {
        return;
    }

    writeLog(level, message);
}

void Logger::trace(const std::string& message) {
    log(LogLevel::Trace, message);
}

void Logger::debug(const std::string& message) {
    log(LogLevel::Debug, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::Info, message);
}

void Logger::warning(const std::string& message) {
    log(LogLevel::Warning, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::Error, message);
}

void Logger::fatal(const std::string& message) {
    log(LogLevel::Fatal, message);
}

// ============== 私有方法 ==============

void Logger::writeLog(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex_);

    std::string formatted = formatTimestamp() + " [" +
                           levelToString(level) + "] " + message;

    // 使用内部缓冲区
    internal::Buffer buffer(constants::MAX_LOG_MESSAGE_LENGTH);
    buffer.write(formatted.c_str(), formatted.size());

    // 输出到控制台
    if (console_enabled_) {
        std::cout << formatted << std::endl;
    }

    // 输出到文件
    if (file_stream_.is_open()) {
        file_stream_ << formatted << std::endl;
    }

    // 回调
    if (callback_) {
        callback_(level, message);
    }
}

std::string Logger::formatTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::Trace:   return "TRACE";
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Info:    return "INFO ";
        case LogLevel::Warning: return "WARN ";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Fatal:   return "FATAL";
        default:                return "?????";
    }
}

}  // namespace mylib
