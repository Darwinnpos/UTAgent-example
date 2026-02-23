/**
 * internal.h - 核心模块内部共享类型
 *
 * 测试场景：
 * - 内部头文件（不在 include/ 目录）
 * - 被同模块其他文件引用
 */

#ifndef SRC_CORE_INTERNAL_H
#define SRC_CORE_INTERNAL_H

#include "../common/macros.h"      // 相对路径引用公共宏
#include "../common/constants.h"   // 相对路径引用公共常量

#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <queue>
#include <mutex>

namespace mylib {
namespace internal {

// ============== 内部状态枚举 ==============

enum class EngineState : int {
    Uninitialized = 0,
    Initializing = 1,
    Running = 2,
    Pausing = 3,
    Paused = 4,
    Stopping = 5,
    Stopped = 6,
    Error = -1
};

// ============== 任务类型 ==============

enum class TaskType : int {
    Immediate = 0,   // 立即执行
    Deferred = 1,    // 延迟执行
    Periodic = 2,    // 周期执行
    OneShot = 3      // 一次性
};

enum class TaskPriority : int {
    Low = 0,
    Normal = 1,
    High = 2,
    Critical = 3
};

// ============== 内部任务结构 ==============

struct Task {
    uint64_t id;
    TaskType type;
    TaskPriority priority;
    uint64_t scheduled_time_ms;
    uint64_t interval_ms;  // 仅用于 Periodic
    std::function<void()> callback;

    bool operator<(const Task& other) const {
        // 优先级高的先执行，相同优先级按时间
        if (priority != other.priority) {
            return static_cast<int>(priority) < static_cast<int>(other.priority);
        }
        return scheduled_time_ms > other.scheduled_time_ms;
    }
};

// ============== 内部统计信息 ==============

struct EngineStats {
    std::atomic<uint64_t> tasks_executed{0};
    std::atomic<uint64_t> tasks_failed{0};
    std::atomic<uint64_t> bytes_processed{0};
    std::atomic<uint64_t> connections_total{0};
    std::atomic<uint64_t> connections_active{0};
    std::atomic<uint64_t> uptime_seconds{0};

    void reset() {
        tasks_executed = 0;
        tasks_failed = 0;
        bytes_processed = 0;
        connections_total = 0;
        connections_active = 0;
        uptime_seconds = 0;
    }
};

// ============== 内部工具函数 ==============

inline uint64_t getCurrentTimeMs() {
    // 简化实现
    return 0;
}

inline std::string stateToString(EngineState state) {
    switch (state) {
        case EngineState::Uninitialized: return "Uninitialized";
        case EngineState::Initializing: return "Initializing";
        case EngineState::Running: return "Running";
        case EngineState::Pausing: return "Pausing";
        case EngineState::Paused: return "Paused";
        case EngineState::Stopping: return "Stopping";
        case EngineState::Stopped: return "Stopped";
        case EngineState::Error: return "Error";
        default: return "Unknown";
    }
}

}  // namespace internal
}  // namespace mylib

#endif  // SRC_CORE_INTERNAL_H
