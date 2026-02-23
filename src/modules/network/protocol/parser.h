/**
 * parser.h - 协议解析器
 *
 * 测试场景：
 * - 最深层目录头文件 (4层)
 * - 父目录引用 ../connection.h
 * - 多层跨模块引用
 */

#ifndef SRC_MODULES_NETWORK_PROTOCOL_PARSER_H
#define SRC_MODULES_NETWORK_PROTOCOL_PARSER_H

#include "../connection.h"                  // 父目录引用
#include "../../../utils/internal/buffer.h" // Buffer 类 (3层)

#include "../../../common/macros.h"      // 公共宏 (3层)
#include "../../../common/constants.h"   // 公共常量 (3层)
#include "../../../../inc/mylib/types.h" // 公开类型 (4层)

#include <string>
#include <vector>
#include <optional>
#include <memory>

namespace mylib {
namespace network {
namespace protocol {

// 消息类型
enum class MessageType : uint8_t {
    Handshake = 0x01,
    Data = 0x02,
    Heartbeat = 0x03,
    Ack = 0x04,
    Error = 0xFF
};

// 消息头
struct MessageHeader {
    MessageType type;
    uint32_t sequence;
    uint32_t payload_length;
    uint32_t checksum;
};

// 解析后的消息
struct Message {
    MessageHeader header;
    std::vector<uint8_t> payload;

    bool isValid() const {
        return header.payload_length == payload.size();
    }
};

// 握手信息
struct Handshake {
    uint16_t version_major;
    uint16_t version_minor;
    std::string client_id;
    uint64_t timestamp;
};

/**
 * Parser - 协议解析器
 *
 * 负责解析和序列化网络协议消息
 */
class Parser {
public:
    Parser();
    ~Parser();

    MYLIB_DISALLOW_COPY_AND_MOVE(Parser);

    // 解析方法
    std::optional<Message> parse(const void* data, size_t size);
    std::optional<Handshake> parseHandshake(const void* data, size_t size);

    // 序列化方法
    std::vector<uint8_t> serialize(const Message& msg);
    std::vector<uint8_t> serializeHandshake(const Handshake& handshake);

    // 工具方法
    static uint32_t calculateChecksum(const void* data, size_t size);
    static bool validateChecksum(const Message& msg);

    // 状态
    size_t getBytesProcessed() const { return bytes_processed_; }
    size_t getMessagesProcessed() const { return messages_processed_; }
    void resetStats();

private:
    bool parseHeader(const void* data, size_t size, MessageHeader& header);
    bool parsePayload(const void* data, size_t size, const MessageHeader& header,
                      std::vector<uint8_t>& payload);

    size_t bytes_processed_;
    size_t messages_processed_;
    std::unique_ptr<internal::Buffer> buffer_;
};

}  // namespace protocol
}  // namespace network
}  // namespace mylib

#endif  // SRC_MODULES_NETWORK_PROTOCOL_PARSER_H
