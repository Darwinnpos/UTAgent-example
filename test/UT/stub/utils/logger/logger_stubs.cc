// logger_stubs.cc
#include "logger_stubs.h"
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <stdexcept>

// ============================================================
// MockBuffer Implementation
// ============================================================

namespace mylib {
namespace internal {
namespace stub {

void MockBuffer::reserve(size_t new_capacity) {
    // Stub: do nothing
}

void MockBuffer::resize(size_t new_size) {
    // Stub: do nothing
}

void MockBuffer::clear() {
    // Stub: do nothing
}

void MockBuffer::shrinkToFit() {
    // Stub: do nothing
}

uint8_t* MockBuffer::data() {
    static uint8_t static_data[1] = {0};
    return static_data;
}

const uint8_t* MockBuffer::data() const {
    static const uint8_t static_data[1] = {0};
    return static_data;
}

uint8_t& MockBuffer::at(size_t index) {
    static uint8_t static_val = 0;
    return static_val;
}

const uint8_t& MockBuffer::at(size_t index) const {
    static const uint8_t static_val = 0;
    return static_val;
}

size_t MockBuffer::write(const void* data, size_t size) {
    // Stub: return size (pretend successful write)
    return size;
}

size_t MockBuffer::read(void* dest, size_t size) {
    // Stub: return 0 (no data available)
    return 0;
}

void MockBuffer::append(const Buffer& other) {
    // Stub: do nothing
}

void MockBuffer::append(const void* data, size_t size) {
    // Stub: do nothing
}

void MockBuffer::swap(Buffer& other) noexcept {
    // Stub: do nothing
}

Buffer MockBuffer::clone() const {
    // Stub: return empty Buffer
    return Buffer{};
}

}  // namespace stub
}  // namespace internal
}  // namespace mylib

// ============================================================
// MockResult Implementation
// ============================================================

namespace mylib {
namespace stub {

MockResult MockResult::success() {
    MockResult res;
    res.error = ErrorCode::Success;
    res.message = "";
    return res;
}

MockResult MockResult::failure(ErrorCode err, const std::string& msg) {
    MockResult res;
    res.error = err;
    res.message = msg;
    return res;
}

bool MockResult::isSuccess() const {
    return error == ErrorCode::Success;
}

bool MockResult::isError() const {
    return error != ErrorCode::Success;
}

}  // namespace stub
}  // namespace mylib

// ============================================================
// Global Mock Pointer Definitions
// ============================================================

namespace mylib {
namespace internal {
namespace stub {
    MockBuffer* g_mock_Buffer = nullptr;
}  // namespace stub
}  // namespace internal
}  // namespace mylib

namespace mylib {
namespace stub {
    MockResult* g_mock_Result = nullptr;
}  // namespace stub
}  // namespace mylib

// ============================================================
// Buffer and Result<void> Stub Implementations (fallbacks)
// ============================================================

namespace mylib::internal {

// Only provide stub implementations for methods that are NOT already defined inline in buffer.h
// The following methods have inline implementations in buffer.h, so we skip them:
// - size_t capacity() const
// - size_t size() const  
// - bool empty() const
// - uint8_t* data()
// - const uint8_t* data() const

void Buffer::reserve(size_t new_capacity) {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->reserve(new_capacity);
    }
}

void Buffer::resize(size_t new_size) {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->resize(new_size);
    }
}

void Buffer::clear() {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->clear();
    }
}

void Buffer::shrinkToFit() {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->shrinkToFit();
    }
}

uint8_t& Buffer::at(size_t index) {
    if (stub::g_mock_Buffer) {
        return stub::g_mock_Buffer->at(index);
    }
    static uint8_t fallback_val = 0;
    return fallback_val;
}

const uint8_t& Buffer::at(size_t index) const {
    if (stub::g_mock_Buffer) {
        return stub::g_mock_Buffer->at(index);
    }
    static const uint8_t fallback_val = 0;
    return fallback_val;
}

size_t Buffer::write(const void* data, size_t size) {
    if (stub::g_mock_Buffer) {
        return stub::g_mock_Buffer->write(data, size);
    }
    return 0;
}

size_t Buffer::read(void* dest, size_t size) {
    if (stub::g_mock_Buffer) {
        return stub::g_mock_Buffer->read(dest, size);
    }
    return 0;
}

void Buffer::append(const Buffer& other) {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->append(other);
    }
}

void Buffer::append(const void* data, size_t size) {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->append(data, size);
    }
}

void Buffer::swap(Buffer& other) noexcept {
    if (stub::g_mock_Buffer) {
        stub::g_mock_Buffer->swap(other);
    }
}

Buffer Buffer::clone() const {
    if (stub::g_mock_Buffer) {
        return stub::g_mock_Buffer->clone();
    }
    return Buffer{};
}

}  // namespace mylib::internal

namespace mylib {

// Result<void> stubs are static methods, so handled in MockResult.
// No instance methods needed.

}  // namespace mylib