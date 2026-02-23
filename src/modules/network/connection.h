/**
 * connection.h - 网络连接管理
 *
 * 测试场景：
 * - modules 子目录头文件
 * - 被子目录 protocol/ 引用
 * - 被兄弟目录 storage/ 引用
 */

#ifndef SRC_MODULES_NETWORK_CONNECTION_H
#define SRC_MODULES_NETWORK_CONNECTION_H

#include "../../common/macros.h"        // 公共宏 (2层)
#include "../../common/constants.h"     // 公共常量 (2层)
#include "../../../inc/mylib/types.h"   // 公开类型 (3层)

#include <string>
#include <memory>
#include <functional>
#include <vector>

namespace mylib {
namespace network {

// 连接状态
enum class ConnectionState : int {
    Disconnected = 0,
    Connecting = 1,
    Connected = 2,
    Disconnecting = 3,
    Error = -1
};

// 连接信息
struct ConnectionInfo {
    int id;
    std::string remote_host;
    int remote_port;
    std::string local_host;
    int local_port;
    ConnectionState state;
    uint64_t connected_time_ms;
    uint64_t bytes_sent;
    uint64_t bytes_received;
};

/**
 * Connection - 网络连接类
 */
class Connection {
public:
    Connection();
    explicit Connection(int id);
    ~Connection();

    MYLIB_DISALLOW_COPY(Connection);

    // 移动支持
    Connection(Connection&& other) noexcept;
    Connection& operator=(Connection&& other) noexcept;

    // 连接管理
    Result<void> connect(const std::string& host, int port);
    Result<void> disconnect();
    bool isConnected() const;
    ConnectionState getState() const;

    // 数据传输
    Result<size_t> send(const void* data, size_t size);
    Result<std::vector<uint8_t>> receive(size_t max_size);

    // 配置
    void setTimeout(uint32_t timeout_ms);
    void setBufferSize(size_t size);

    // 信息获取
    int getId() const { return info_.id; }
    const ConnectionInfo& getInfo() const { return info_; }

    // 回调
    void setOnData(DataCallback callback);
    void setOnDisconnect(std::function<void()> callback);

private:
    ConnectionInfo info_;
    uint32_t timeout_ms_;
    size_t buffer_size_;
    DataCallback on_data_;
    std::function<void()> on_disconnect_;

    class Impl;
    std::unique_ptr<Impl> impl_;
};

/**
 * ConnectionPool - 连接池
 */
class ConnectionPool {
public:
    explicit ConnectionPool(size_t max_connections);
    ~ConnectionPool();

    MYLIB_DISALLOW_COPY_AND_MOVE(ConnectionPool);

    std::shared_ptr<Connection> acquire();
    void release(std::shared_ptr<Connection> conn);

    size_t getActiveCount() const;
    size_t getAvailableCount() const;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace network
}  // namespace mylib

#endif  // SRC_MODULES_NETWORK_CONNECTION_H
