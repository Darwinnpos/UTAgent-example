/**
 * api.h - 公开API接口
 *
 * 测试场景：
 * - 公开API头文件（外部使用）
 * - 同目录引用 types.h
 * - pimpl 隐藏内部实现
 */

#ifndef MYLIB_API_H
#define MYLIB_API_H

#include "types.h"  // 同目录引用

#include <memory>
#include <string>
#include <vector>

namespace mylib {

// ============== 库初始化/清理 ==============

/**
 * 初始化库
 * @param config 配置参数
 * @return 错误码
 */
ErrorCode initialize(const Config& config = Config{});

/**
 * 清理库资源
 */
void shutdown();

/**
 * 检查库是否已初始化
 */
bool isInitialized();

/**
 * 获取库版本字符串
 */
std::string getVersion();

// ============== 主要API类（使用 pimpl） ==============

/**
 * Client - 客户端接口
 *
 * 使用 pimpl 隐藏内部实现细节
 */
class Client {
public:
    Client();
    explicit Client(const Config& config);
    ~Client();

    // 禁用拷贝
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    // 允许移动
    Client(Client&& other) noexcept;
    Client& operator=(Client&& other) noexcept;

    // 连接管理
    Result<void> connect(const std::string& host, int port);
    Result<void> disconnect();
    bool isConnected() const;

    // 数据传输
    Result<size_t> send(const void* data, size_t size);
    Result<std::vector<uint8_t>> receive(size_t max_size);

    // 回调设置
    void setErrorCallback(ErrorCallback callback);
    void setDataCallback(DataCallback callback);

    // 配置
    void setTimeout(uint32_t timeout_ms);
    uint32_t getTimeout() const;

private:
    class Impl;  // 前向声明实现类
    std::unique_ptr<Impl> impl_;
};

/**
 * Server - 服务器接口
 */
class Server {
public:
    Server();
    explicit Server(const Config& config);
    ~Server();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    Server(Server&& other) noexcept;
    Server& operator=(Server&& other) noexcept;

    // 服务管理
    Result<void> start(int port);
    Result<void> stop();
    bool isRunning() const;

    // 连接管理
    int getConnectionCount() const;
    Result<void> broadcast(const void* data, size_t size);
    Result<void> sendTo(int connection_id, const void* data, size_t size);

    // 回调设置
    void setConnectionCallback(ConnectionCallback on_connect);
    void setDisconnectCallback(ConnectionCallback on_disconnect);
    void setDataCallback(DataCallback callback);

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

// ============== 工具函数 ==============

/**
 * 设置全局日志回调
 */
void setLogCallback(LogCallback callback);

/**
 * 设置全局日志级别
 */
void setLogLevel(LogLevel level);

/**
 * 获取最后一次错误信息
 */
std::string getLastError();

}  // namespace mylib

#endif  // MYLIB_API_H
