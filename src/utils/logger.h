/**
 * logger.h - 日志工具接口
 *
 * 测试场景：
 * - src 内部工具头文件
 * - 被多个模块通过相对路径引用
 * - 引用公共头文件
 */

#ifndef SRC_UTILS_LOGGER_H
#define SRC_UTILS_LOGGER_H

#include "../common/macros.h"       // 公共宏
#include "../common/constants.h"    // 公共常量
#include "../../inc/mylib/types.h"  // 公开类型

#include <string>
#include <mutex>
#include <fstream>
#include <functional>

namespace mylib {

/**
 * Logger - 日志记录器
 *
 * 单例模式，线程安全
 */
class Logger {
public:
    // 单例访问
    static Logger& instance();

    MYLIB_DISALLOW_COPY_AND_MOVE(Logger);

    // 配置
    void setLevel(LogLevel level);
    LogLevel getLevel() const;

    void setCallback(LogCallback callback);
    void setOutputFile(const std::string& filepath);
    void enableConsole(bool enable);

    // 日志记录方法
    void log(LogLevel level, const std::string& message);

    void trace(const std::string& message);
    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    void fatal(const std::string& message);

    // 格式化日志
    template<typename... Args>
    void logf(LogLevel level, const char* format, Args... args);

private:
    Logger();
    ~Logger();

    void writeLog(LogLevel level, const std::string& message);
    std::string formatTimestamp() const;
    std::string levelToString(LogLevel level) const;

    LogLevel level_;
    LogCallback callback_;
    std::ofstream file_stream_;
    bool console_enabled_;
    mutable std::mutex mutex_;
};

// ============== 模板实现 ==============

template<typename... Args>
void Logger::logf(LogLevel level, const char* format, Args... args) {
    if (static_cast<int>(level) < static_cast<int>(level_)) {
        return;
    }

    // 简化实现：直接使用 format 作为消息
    log(level, std::string(format));
}

// ============== 便捷宏 ==============

#define LOG_TRACE(msg) mylib::Logger::instance().trace(msg)
#define LOG_DEBUG(msg) mylib::Logger::instance().debug(msg)
#define LOG_INFO(msg)  mylib::Logger::instance().info(msg)
#define LOG_WARN(msg)  mylib::Logger::instance().warning(msg)
#define LOG_ERROR(msg) mylib::Logger::instance().error(msg)
#define LOG_FATAL(msg) mylib::Logger::instance().fatal(msg)

}  // namespace mylib

#endif  // SRC_UTILS_LOGGER_H
