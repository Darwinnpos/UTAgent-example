/**
 * buffer.cpp - 内部缓冲区实现
 *
 * 测试场景：
 * - 深层目录源文件
 * - 同目录引用 buffer.h
 * - 父目录引用 ../logger.h (可选，用于调试)
 * - 公共目录引用 ../../../common/ (3层)
 */

#include "buffer.h"                     // 同目录

#include "../logger.h"                  // 父目录 (用于调试日志)

#include "../../common/constants.h"  // 公共常量 (2层)
#include "../../common/macros.h"     // 公共宏 (2层)

#include <algorithm>
#include <cstring>

namespace mylib {
namespace internal {

// ============== 构造函数 ==============

Buffer::Buffer(size_t initial_capacity)
    : data_(std::make_unique<uint8_t[]>(initial_capacity))
    , capacity_(initial_capacity)
    , size_(0)
    , read_pos_(0) {
}

Buffer::Buffer(const void* data, size_t size)
    : Buffer(size) {
    write(data, size);
}

Buffer::~Buffer() = default;

// ============== 拷贝控制 ==============

Buffer::Buffer(const Buffer& other)
    : data_(std::make_unique<uint8_t[]>(other.capacity_))
    , capacity_(other.capacity_)
    , size_(other.size_)
    , read_pos_(other.read_pos_) {
    std::memcpy(data_.get(), other.data_.get(), size_);
}

Buffer& Buffer::operator=(const Buffer& other) {
    if (this != &other) {
        Buffer temp(other);
        swap(temp);
    }
    return *this;
}

// ============== 移动控制 ==============

Buffer::Buffer(Buffer&& other) noexcept
    : data_(std::move(other.data_))
    , capacity_(other.capacity_)
    , size_(other.size_)
    , read_pos_(other.read_pos_) {
    other.capacity_ = 0;
    other.size_ = 0;
    other.read_pos_ = 0;
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        capacity_ = other.capacity_;
        size_ = other.size_;
        read_pos_ = other.read_pos_;

        other.capacity_ = 0;
        other.size_ = 0;
        other.read_pos_ = 0;
    }
    return *this;
}

// ============== 容量管理 ==============

void Buffer::reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    grow(new_capacity);
}

void Buffer::resize(size_t new_size) {
    if (new_size > capacity_) {
        grow(new_size);
    }

    if (new_size > size_) {
        // 用零填充新增部分
        std::memset(data_.get() + size_, 0, new_size - size_);
    }

    size_ = new_size;
}

void Buffer::clear() {
    size_ = 0;
    read_pos_ = 0;
}

void Buffer::shrinkToFit() {
    if (capacity_ > size_ && size_ > 0) {
        auto new_data = std::make_unique<uint8_t[]>(size_);
        std::memcpy(new_data.get(), data_.get(), size_);
        data_ = std::move(new_data);
        capacity_ = size_;
    }
}

// ============== 数据访问 ==============

uint8_t& Buffer::operator[](size_t index) {
    return data_[index];
}

const uint8_t& Buffer::operator[](size_t index) const {
    return data_[index];
}

uint8_t& Buffer::at(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Buffer index out of range");
    }
    return data_[index];
}

const uint8_t& Buffer::at(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Buffer index out of range");
    }
    return data_[index];
}

// ============== 读写操作 ==============

size_t Buffer::write(const void* data, size_t size) {
    if (size_ + size > capacity_) {
        grow(size_ + size);
    }

    std::memcpy(data_.get() + size_, data, size);
    size_ += size;
    return size;
}

size_t Buffer::read(void* dest, size_t size) {
    size_t available = size_ - read_pos_;
    size_t to_read = std::min(size, available);

    if (to_read > 0) {
        std::memcpy(dest, data_.get() + read_pos_, to_read);
        read_pos_ += to_read;
    }

    return to_read;
}

void Buffer::append(const Buffer& other) {
    append(other.data_.get(), other.size_);
}

void Buffer::append(const void* data, size_t size) {
    write(data, size);
}

// ============== 工具方法 ==============

void Buffer::swap(Buffer& other) noexcept {
    using std::swap;
    swap(data_, other.data_);
    swap(capacity_, other.capacity_);
    swap(size_, other.size_);
    swap(read_pos_, other.read_pos_);
}

Buffer Buffer::clone() const {
    return Buffer(*this);
}

// ============== 私有方法 ==============

void Buffer::grow(size_t min_capacity) {
    size_t new_capacity = capacity_;
    while (new_capacity < min_capacity) {
        new_capacity = (new_capacity == 0) ? constants::MIN_BUFFER_SIZE
                                           : new_capacity * 2;
    }

    // 限制最大容量
    if (new_capacity > constants::MAX_BUFFER_SIZE) {
        if (min_capacity > constants::MAX_BUFFER_SIZE) {
            throw std::length_error("Buffer capacity exceeds maximum");
        }
        new_capacity = min_capacity;
    }

    auto new_data = std::make_unique<uint8_t[]>(new_capacity);
    if (size_ > 0) {
        std::memcpy(new_data.get(), data_.get(), size_);
    }

    data_ = std::move(new_data);
    capacity_ = new_capacity;
}

}  // namespace internal
}  // namespace mylib
