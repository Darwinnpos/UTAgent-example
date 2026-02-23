/**
 * linux.h - Linux平台特定定义
 *
 * 测试场景：条件编译引用的平台头文件
 */

#ifndef COMMON_PLATFORM_LINUX_H
#define COMMON_PLATFORM_LINUX_H

#include <sys/types.h>
#include <unistd.h>

namespace mylib {
namespace platform {

// Linux特定类型
using ProcessId = pid_t;
using FileDescriptor = int;

// Linux特定常量
constexpr FileDescriptor INVALID_FD = -1;
constexpr int PATH_SEPARATOR = '/';

// Linux特定函数
inline ProcessId getCurrentProcessId() {
    return getpid();
}

inline bool isValidFileDescriptor(FileDescriptor fd) {
    return fd >= 0;
}

// Linux信号处理
enum class Signal : int {
    Interrupt = 2,   // SIGINT
    Terminate = 15,  // SIGTERM
    Kill = 9,        // SIGKILL
    User1 = 10,      // SIGUSR1
    User2 = 12       // SIGUSR2
};

}  // namespace platform
}  // namespace mylib

#endif  // COMMON_PLATFORM_LINUX_H
