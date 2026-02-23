/**
 * scheduler.cpp - 任务调度器实现
 *
 * 测试场景：
 * - 深层目录源文件
 * - 同目录引用 scheduler.h
 * - 父目录引用 ../engine.h, ../internal.h
 * - 跨模块引用 ../../utils/logger.h (2层跳转)
 * - 公共目录引用 ../../../common/constants.h (3层跳转)
 */

#include "scheduler.h"                 // 同目录

#include "../engine.h"                 // 父目录
#include "../internal.h"               // 父目录内部

#include "../../utils/logger.h"        // 跨模块 (2层)

#include "../../common/constants.h" // 公共目录 (2层)
#include "../../common/macros.h"    // 公共目录 (2层)

namespace mylib {
namespace internal {

// ============== 构造/析构 ==============

Scheduler::Scheduler()
    : running_(false) {
}

Scheduler::~Scheduler() {
    if (running_) {
        shutdown();
    }
}

// ============== 生命周期 ==============

bool Scheduler::initialize() {
    std::lock_guard<std::mutex> lock(mutex_);

    if (running_) {
        Logger::instance().warning("Scheduler already running");
        return false;
    }

    running_ = true;
    Logger::instance().debug("Scheduler initialized");
    return true;
}

void Scheduler::shutdown() {
    std::lock_guard<std::mutex> lock(mutex_);

    running_ = false;

    // 清空任务队列
    while (!task_queue_.empty()) {
        task_queue_.pop();
    }
    cancelled_tasks_.clear();

    Logger::instance().debug("Scheduler shutdown");
}

// ============== 任务管理 ==============

void Scheduler::addTask(Task task) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (!running_) {
        Logger::instance().warning("Cannot add task: scheduler not running");
        return;
    }

    Logger::instance().trace("Adding task " + std::to_string(task.id));
    task_queue_.push(std::move(task));
}

bool Scheduler::cancelTask(uint64_t task_id) {
    std::lock_guard<std::mutex> lock(mutex_);

    cancelled_tasks_[task_id] = true;
    Logger::instance().debug("Task " + std::to_string(task_id) + " cancelled");
    return true;
}

std::optional<Task> Scheduler::getNextTask() {
    std::lock_guard<std::mutex> lock(mutex_);

    while (!task_queue_.empty()) {
        Task task = task_queue_.top();
        task_queue_.pop();

        // 检查是否被取消
        if (cancelled_tasks_.count(task.id)) {
            cancelled_tasks_.erase(task.id);
            continue;
        }

        // 检查延迟任务是否到时间
        if (task.type == TaskType::Deferred) {
            uint64_t now = getCurrentTimeMs();
            if (task.scheduled_time_ms > now) {
                // 还没到时间，放回队列
                task_queue_.push(std::move(task));
                return std::nullopt;
            }
        }

        // 周期任务重新调度
        if (task.type == TaskType::Periodic) {
            reschedulePeriodicTask(task);
        }

        return task;
    }

    return std::nullopt;
}

// ============== 状态查询 ==============

size_t Scheduler::getPendingCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return task_queue_.size();
}

bool Scheduler::isEmpty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return task_queue_.empty();
}

// ============== 私有方法 ==============

void Scheduler::reschedulePeriodicTask(const Task& task) {
    Task newTask = task;
    newTask.scheduled_time_ms = getCurrentTimeMs() + task.interval_ms;
    task_queue_.push(std::move(newTask));
}

}  // namespace internal
}  // namespace mylib
