/**
 * connection.cpp - 网络连接实现
 *
 * 测试场景：
 * - 同目录引用 connection.h
 * - 子目录引用 protocol/parser.h
 * - 跨模块引用 ../../utils/logger.h (2层)
 * - 跨模块引用 ../../core/engine.h (2层)
 * - 公共目录引用 ../../../common/ (3层)
 */

#include "connection.h"                    // 同目录

#include "protocol/parser.h"               // 子目录

#include "../../utils/logger.h"            // 跨模块 (2层)
#include "../../utils/internal/buffer.h"   // 深层跨模块 (3层)
#include "../../core/engine.h"             // 跨模块核心

#include "../../common/constants.h"     // 公共常量 (2层)
#include "../../common/macros.h"        // 公共宏 (2层)

#include <algorithm>                    // std::find

// 条件编译平台头文件
#if MYLIB_PLATFORM_LINUX
#include "../../common/platform/linux.h"
#elif MYLIB_PLATFORM_WINDOWS
#include "../../common/platform/windows.h"
#endif

namespace mylib {
namespace network {

// ============== Connection::Impl ==============

class Connection::Impl {
public:
    Impl() : socket_fd_(platform::INVALID_FD) {}
    ~Impl() { close(); }

    void close() {
        if (platform::isValidFileDescriptor(socket_fd_)) {
            // 关闭 socket
            socket_fd_ = platform::INVALID_FD;
        }
    }

private:
    platform::FileDescriptor socket_fd_;
    internal::Buffer recv_buffer_;
    internal::Buffer send_buffer_;
};

// ============== Connection ==============

Connection::Connection()
    : timeout_ms_(constants::DEFAULT_TIMEOUT_MS)
    , buffer_size_(constants::DEFAULT_BUFFER_SIZE)
    , impl_(std::make_unique<Impl>()) {
    info_.id = 0;
    info_.state = ConnectionState::Disconnected;
    info_.bytes_sent = 0;
    info_.bytes_received = 0;
}

Connection::Connection(int id)
    : Connection() {
    info_.id = id;
}

Connection::~Connection() {
    if (isConnected()) {
        disconnect();
    }
}

Connection::Connection(Connection&& other) noexcept
    : info_(std::move(other.info_))
    , timeout_ms_(other.timeout_ms_)
    , buffer_size_(other.buffer_size_)
    , on_data_(std::move(other.on_data_))
    , on_disconnect_(std::move(other.on_disconnect_))
    , impl_(std::move(other.impl_)) {
    other.info_.state = ConnectionState::Disconnected;
}

Connection& Connection::operator=(Connection&& other) noexcept {
    if (this != &other) {
        info_ = std::move(other.info_);
        timeout_ms_ = other.timeout_ms_;
        buffer_size_ = other.buffer_size_;
        on_data_ = std::move(other.on_data_);
        on_disconnect_ = std::move(other.on_disconnect_);
        impl_ = std::move(other.impl_);
        other.info_.state = ConnectionState::Disconnected;
    }
    return *this;
}

// ============== 连接管理 ==============

Result<void> Connection::connect(const std::string& host, int port) {
    if (info_.state != ConnectionState::Disconnected) {
        return Result<void>::failure(ErrorCode::InvalidArgument,
                                     "Already connected or connecting");
    }

    Logger::instance().info("Connecting to " + host + ":" + std::to_string(port));
    info_.state = ConnectionState::Connecting;

    // 模拟连接过程
    info_.remote_host = host;
    info_.remote_port = port;

    // 使用协议解析器验证
    protocol::Parser parser;
    auto handshake = parser.parseHandshake(nullptr, 0);
    if (!handshake) {
        info_.state = ConnectionState::Error;
        Logger::instance().error("Handshake failed");
        return Result<void>::failure(ErrorCode::ConnectionFailed, "Handshake failed");
    }

    info_.state = ConnectionState::Connected;
    info_.connected_time_ms = internal::getCurrentTimeMs();

    Logger::instance().info("Connected to " + host);
    return Result<void>::success();
}

Result<void> Connection::disconnect() {
    if (info_.state == ConnectionState::Disconnected) {
        return Result<void>::success();
    }

    info_.state = ConnectionState::Disconnecting;
    Logger::instance().info("Disconnecting from " + info_.remote_host);

    impl_->close();

    info_.state = ConnectionState::Disconnected;

    if (on_disconnect_) {
        on_disconnect_();
    }

    Logger::instance().info("Disconnected");
    return Result<void>::success();
}

bool Connection::isConnected() const {
    return info_.state == ConnectionState::Connected;
}

ConnectionState Connection::getState() const {
    return info_.state;
}

// ============== 数据传输 ==============

Result<size_t> Connection::send(const void* data, size_t size) {
    if (!isConnected()) {
        return Result<size_t>::failure(ErrorCode::NotInitialized, "Not connected");
    }

    // 模拟发送
    info_.bytes_sent += size;
    return Result<size_t>::success(size);
}

Result<std::vector<uint8_t>> Connection::receive(size_t max_size) {
    if (!isConnected()) {
        return Result<std::vector<uint8_t>>::failure(
            ErrorCode::NotInitialized, "Not connected");
    }

    // 模拟接收
    std::vector<uint8_t> data;
    return Result<std::vector<uint8_t>>::success(std::move(data));
}

// ============== 配置 ==============

void Connection::setTimeout(uint32_t timeout_ms) {
    timeout_ms_ = timeout_ms;
}

void Connection::setBufferSize(size_t size) {
    buffer_size_ = size;
}

void Connection::setOnData(DataCallback callback) {
    on_data_ = std::move(callback);
}

void Connection::setOnDisconnect(std::function<void()> callback) {
    on_disconnect_ = std::move(callback);
}

// ============== ConnectionPool::Impl ==============

class ConnectionPool::Impl {
public:
    explicit Impl(size_t max_conn) : max_connections_(max_conn) {}

    std::vector<std::shared_ptr<Connection>> available_;
    std::vector<std::shared_ptr<Connection>> active_;
    size_t max_connections_;
    std::mutex mutex_;
};

// ============== ConnectionPool ==============

ConnectionPool::ConnectionPool(size_t max_connections)
    : impl_(std::make_unique<Impl>(max_connections)) {
    Logger::instance().debug("ConnectionPool created with max " +
                            std::to_string(max_connections) + " connections");
}

ConnectionPool::~ConnectionPool() = default;

std::shared_ptr<Connection> ConnectionPool::acquire() {
    std::lock_guard<std::mutex> lock(impl_->mutex_);

    if (!impl_->available_.empty()) {
        auto conn = impl_->available_.back();
        impl_->available_.pop_back();
        impl_->active_.push_back(conn);
        return conn;
    }

    if (impl_->active_.size() >= impl_->max_connections_) {
        Logger::instance().warning("Connection pool exhausted");
        return nullptr;
    }

    auto conn = std::make_shared<Connection>(
        static_cast<int>(impl_->active_.size() + 1));
    impl_->active_.push_back(conn);
    return conn;
}

void ConnectionPool::release(std::shared_ptr<Connection> conn) {
    std::lock_guard<std::mutex> lock(impl_->mutex_);

    auto it = std::find(impl_->active_.begin(), impl_->active_.end(), conn);
    if (it != impl_->active_.end()) {
        impl_->active_.erase(it);
        impl_->available_.push_back(conn);
    }
}

size_t ConnectionPool::getActiveCount() const {
    std::lock_guard<std::mutex> lock(impl_->mutex_);
    return impl_->active_.size();
}

size_t ConnectionPool::getAvailableCount() const {
    std::lock_guard<std::mutex> lock(impl_->mutex_);
    return impl_->available_.size();
}

}  // namespace network
}  // namespace mylib
