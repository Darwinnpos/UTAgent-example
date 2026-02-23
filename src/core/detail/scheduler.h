/**
 * scheduler.h - 任务调度器（内部实现）
 *
 * 测试场景：
 * - 深层目录的内部头文件
 * - 父目录引用 ../internal.h
 * - 跨模块引用 ../../utils/logger.h
 */

#ifndef SRC_CORE_DETAIL_SCHEDULER_H
#define SRC_CORE_DETAIL_SCHEDULER_H

#include "../internal.h"              // 父目录引用

#include <queue>
#include <mutex>
#include <optional>
#include <unordered_map>

namespace mylib {
namespace internal {

/**
 * Scheduler - 任务调度器
 *
 * 管理任务队列，按优先级和时间调度执行
 */
class Scheduler {
public:
    Scheduler();
    ~Scheduler();

    MYLIB_DISALLOW_COPY_AND_MOVE(Scheduler);

    // 生命周期
    bool initialize();
    void shutdown();

    // 任务管理
    void addTask(Task task);
    bool cancelTask(uint64_t task_id);
    std::optional<Task> getNextTask();

    // 状态查询
    size_t getPendingCount() const;
    bool isEmpty() const;

private:
    void reschedulePeriodicTask(const Task& task);

    std::priority_queue<Task> task_queue_;
    std::unordered_map<uint64_t, bool> cancelled_tasks_;
    mutable std::mutex mutex_;
    bool running_;
};

}  // namespace internal
}  // namespace mylib

#endif  // SRC_CORE_DETAIL_SCHEDULER_H
