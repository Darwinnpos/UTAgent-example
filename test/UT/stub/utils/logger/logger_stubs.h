// logger_stubs.h
#ifndef LOGGER_STUBS_H
#define LOGGER_STUBS_H

// Include dependencies to get definitions for Buffer and Result
// Use correct paths relative to -I include flags
#include "internal/buffer.h"
#include "mylib/types.h"

// Mock classes for stubbing (non-virtual stub implementations)
namespace mylib {
namespace internal {
namespace stub {

class MockBuffer {
public:
    void reserve(size_t new_capacity);
    void resize(size_t new_size);
    void clear();
    void shrinkToFit();
    uint8_t* data();
    const uint8_t* data() const;
    uint8_t& at(size_t index);
    const uint8_t& at(size_t index) const;
    size_t write(const void* data, size_t size);
    size_t read(void* dest, size_t size);
    void append(const Buffer& other);
    void append(const void* data, size_t size);
    void swap(Buffer& other) noexcept;
    Buffer clone() const;
};

}  // namespace stub
}  // namespace internal

namespace stub {

class MockResult {
public:
    static MockResult success();
    static MockResult failure(ErrorCode err, const std::string& msg = "");
    bool isSuccess() const;
    bool isError() const;
    ErrorCode error;
    std::string message;
};

}  // namespace stub
}  // namespace mylib

// Global mock pointers
namespace mylib {
namespace internal {
namespace stub {
    extern MockBuffer* g_mock_Buffer;
}  // namespace stub
}  // namespace internal
}  // namespace mylib

namespace mylib {
namespace stub {
    extern MockResult* g_mock_Result;
}  // namespace stub
}  // namespace mylib

#endif  // LOGGER_STUBS_H