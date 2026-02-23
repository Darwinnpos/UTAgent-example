/**
 * parser.cpp - 协议解析器实现
 *
 * 测试场景：
 * - 最深层源文件 (4层)
 * - 同目录引用 parser.h
 * - 父目录引用 ../connection.h
 * - 多层跨模块引用:
 *   - ../../../utils/logger.h (3层)
 *   - ../../../utils/internal/buffer.h (4层)
 *   - ../../../core/engine.h (3层)
 * - 公共目录引用 ../../../../common/ (4层)
 */

#include "parser.h"                          // 同目录

#include "../connection.h"                   // 父目录

#include "../../../utils/logger.h"           // 跨模块 (3层)
#include "../../../utils/internal/buffer.h"  // 深层跨模块 (4层)
#include "../../../core/engine.h"            // 跨模块核心 (3层)

#include "../../../common/constants.h"    // 公共常量 (3层)
#include "../../../common/macros.h"       // 公共宏 (3层)

#include <cstring>
#include <numeric>

namespace mylib {
namespace network {
namespace protocol {

// ============== 构造/析构 ==============

Parser::Parser()
    : bytes_processed_(0)
    , messages_processed_(0)
    , buffer_(std::make_unique<internal::Buffer>(
          constants::MAX_PACKET_SIZE)) {
    Logger::instance().debug("Protocol parser initialized");
}

Parser::~Parser() = default;

// ============== 解析方法 ==============

std::optional<Message> Parser::parse(const void* data, size_t size) {
    if (!data || size < sizeof(MessageHeader)) {
        Logger::instance().trace("Insufficient data for parsing");
        return std::nullopt;
    }

    Message msg;

    // 解析头部
    if (!parseHeader(data, size, msg.header)) {
        Logger::instance().warning("Failed to parse message header");
        return std::nullopt;
    }

    // 检查数据完整性
    size_t total_size = sizeof(MessageHeader) + msg.header.payload_length;
    if (size < total_size) {
        Logger::instance().trace("Incomplete message, need more data");
        return std::nullopt;
    }

    // 解析载荷
    const uint8_t* payload_data =
        static_cast<const uint8_t*>(data) + sizeof(MessageHeader);

    if (!parsePayload(payload_data, msg.header.payload_length,
                      msg.header, msg.payload)) {
        Logger::instance().warning("Failed to parse payload");
        return std::nullopt;
    }

    // 验证校验和
    if (!validateChecksum(msg)) {
        Logger::instance().error("Checksum validation failed");
        return std::nullopt;
    }

    bytes_processed_ += total_size;
    messages_processed_++;

    return msg;
}

std::optional<Handshake> Parser::parseHandshake(const void* data, size_t size) {
    MYLIB_UNUSED(data);
    MYLIB_UNUSED(size);

    // 简化实现：返回默认握手信息
    Handshake hs;
    hs.version_major = constants::VERSION_MAJOR;
    hs.version_minor = constants::VERSION_MINOR;
    hs.client_id = "client_" + std::to_string(internal::getCurrentTimeMs());
    hs.timestamp = internal::getCurrentTimeMs();

    Logger::instance().debug("Handshake parsed: " + hs.client_id);
    return hs;
}

// ============== 序列化方法 ==============

std::vector<uint8_t> Parser::serialize(const Message& msg) {
    std::vector<uint8_t> result;
    result.reserve(sizeof(MessageHeader) + msg.payload.size());

    // 序列化头部
    const uint8_t* header_bytes = reinterpret_cast<const uint8_t*>(&msg.header);
    result.insert(result.end(), header_bytes,
                  header_bytes + sizeof(MessageHeader));

    // 序列化载荷
    result.insert(result.end(), msg.payload.begin(), msg.payload.end());

    return result;
}

std::vector<uint8_t> Parser::serializeHandshake(const Handshake& handshake) {
    std::vector<uint8_t> result;

    // 简化实现
    result.push_back(static_cast<uint8_t>(handshake.version_major));
    result.push_back(static_cast<uint8_t>(handshake.version_minor));

    // 添加 client_id 长度和内容
    uint16_t id_len = static_cast<uint16_t>(handshake.client_id.size());
    result.push_back(static_cast<uint8_t>(id_len >> 8));
    result.push_back(static_cast<uint8_t>(id_len & 0xFF));
    result.insert(result.end(), handshake.client_id.begin(),
                  handshake.client_id.end());

    return result;
}

// ============== 工具方法 ==============

uint32_t Parser::calculateChecksum(const void* data, size_t size) {
    if (!data || size == 0) {
        return 0;
    }

    const uint8_t* bytes = static_cast<const uint8_t*>(data);
    return std::accumulate(bytes, bytes + size, 0u);
}

bool Parser::validateChecksum(const Message& msg) {
    if (msg.payload.empty()) {
        return msg.header.checksum == 0;
    }

    uint32_t calculated = calculateChecksum(msg.payload.data(),
                                            msg.payload.size());
    return calculated == msg.header.checksum;
}

void Parser::resetStats() {
    bytes_processed_ = 0;
    messages_processed_ = 0;
}

// ============== 私有方法 ==============

bool Parser::parseHeader(const void* data, size_t size,
                         MessageHeader& header) {
    if (size < sizeof(MessageHeader)) {
        return false;
    }

    std::memcpy(&header, data, sizeof(MessageHeader));

    // 基本验证
    if (header.payload_length > constants::MAX_PACKET_SIZE) {
        Logger::instance().error("Payload too large: " +
                                std::to_string(header.payload_length));
        return false;
    }

    return true;
}

bool Parser::parsePayload(const void* data, size_t size,
                          const MessageHeader& header,
                          std::vector<uint8_t>& payload) {
    MYLIB_UNUSED(header);

    if (size == 0) {
        payload.clear();
        return true;
    }

    const uint8_t* bytes = static_cast<const uint8_t*>(data);
    payload.assign(bytes, bytes + size);
    return true;
}

}  // namespace protocol
}  // namespace network
}  // namespace mylib
