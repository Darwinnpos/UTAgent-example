/**
 * buffer.h - 内部缓冲区
 *
 * 测试场景：
 * - 深层内部头文件
 * - 被父目录引用 ../logger.cpp
 * - 被其他模块通过长路径引用
 */

#ifndef SRC_UTILS_INTERNAL_BUFFER_H
#define SRC_UTILS_INTERNAL_BUFFER_H

#include "../../common/macros.h"     // 公共宏 (2层)
#include "../../common/constants.h"  // 公共常量 (2层)

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>

namespace mylib {
namespace internal {

/**
 * Buffer - 动态缓冲区
 *
 * 用于高效的内存数据操作
 */
class Buffer {
public:
    // 构造函数
    explicit Buffer(size_t initial_capacity = constants::DEFAULT_BUFFER_SIZE);
    Buffer(const void* data, size_t size);

    ~Buffer();

    // 拷贝控制
    Buffer(const Buffer& other);
    Buffer& operator=(const Buffer& other);

    // 移动控制
    Buffer(Buffer&& other) noexcept;
    Buffer& operator=(Buffer&& other) noexcept;

    // 容量管理
    size_t capacity() const { return capacity_; }
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void reserve(size_t new_capacity);
    void resize(size_t new_size);
    void clear();
    void shrinkToFit();

    // 数据访问
    uint8_t* data() { return data_.get(); }
    const uint8_t* data() const { return data_.get(); }

    uint8_t& operator[](size_t index);
    const uint8_t& operator[](size_t index) const;

    uint8_t& at(size_t index);
    const uint8_t& at(size_t index) const;

    // 读写操作
    size_t write(const void* data, size_t size);
    size_t read(void* dest, size_t size);

    void append(const Buffer& other);
    void append(const void* data, size_t size);

    // 位置管理
    size_t readPosition() const { return read_pos_; }
    size_t writePosition() const { return size_; }
    void resetReadPosition() { read_pos_ = 0; }

    // 工具方法
    void swap(Buffer& other) noexcept;
    Buffer clone() const;

private:
    void grow(size_t min_capacity);

    std::unique_ptr<uint8_t[]> data_;
    size_t capacity_;
    size_t size_;
    size_t read_pos_;
};

// ============== 便捷函数 ==============

inline void swap(Buffer& a, Buffer& b) noexcept {
    a.swap(b);
}

}  // namespace internal
}  // namespace mylib

#endif  // SRC_UTILS_INTERNAL_BUFFER_H
