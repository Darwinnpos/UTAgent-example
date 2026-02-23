/**
 * windows.h - Windows平台特定定义
 *
 * 测试场景：条件编译引用的平台头文件
 */

#ifndef COMMON_PLATFORM_WINDOWS_H
#define COMMON_PLATFORM_WINDOWS_H

// 模拟Windows类型（不实际包含Windows.h）
namespace mylib {
namespace platform {

// Windows特定类型
using ProcessId = unsigned long;  // DWORD
using FileDescriptor = void*;     // HANDLE

// Windows特定常量
constexpr FileDescriptor INVALID_FD = nullptr;  // INVALID_HANDLE_VALUE
constexpr int PATH_SEPARATOR = '\\';

// Windows特定函数
inline ProcessId getCurrentProcessId() {
    return 0;  // 模拟实现
}

inline bool isValidFileDescriptor(FileDescriptor fd) {
    return fd != nullptr && fd != reinterpret_cast<void*>(-1);
}

// Windows错误码
enum class WinError : unsigned long {
    Success = 0,
    FileNotFound = 2,
    AccessDenied = 5,
    InvalidHandle = 6,
    NotEnoughMemory = 8,
    InvalidParameter = 87
};

}  // namespace platform
}  // namespace mylib

#endif  // COMMON_PLATFORM_WINDOWS_H
