/**
 * engine.h - 核心引擎接口
 *
 * 测试场景：
 * - src 内部头文件
 * - 同目录引用 internal.h
 * - 被子目录 detail/ 引用
 */

#ifndef SRC_CORE_ENGINE_H
#define SRC_CORE_ENGINE_H

#include "internal.h"  // 同目录内部头文件

#include <memory>
#include <functional>
#include <string>

namespace mylib {

// 前向声明
namespace internal {
    class Scheduler;
}

/**
 * Engine - 核心引擎类
 *
 * 负责任务调度和资源管理
 */
class Engine {
public:
    Engine();
    ~Engine();

    MYLIB_DISALLOW_COPY_AND_MOVE(Engine);

    // 生命周期管理
    bool initialize();
    void shutdown();
    bool isRunning() const;

    // 状态查询
    internal::EngineState getState() const;
    std::string getStateString() const;

    // 任务管理
    uint64_t scheduleTask(std::function<void()> callback,
                          internal::TaskType type = internal::TaskType::Immediate,
                          internal::TaskPriority priority = internal::TaskPriority::Normal);

    uint64_t scheduleDelayed(std::function<void()> callback,
                             uint64_t delay_ms,
                             internal::TaskPriority priority = internal::TaskPriority::Normal);

    uint64_t schedulePeriodic(std::function<void()> callback,
                              uint64_t interval_ms,
                              internal::TaskPriority priority = internal::TaskPriority::Normal);

    bool cancelTask(uint64_t task_id);

    // 统计信息
    const internal::EngineStats& getStats() const;
    void resetStats();

    // 单例访问
    static Engine& instance();

private:
    void run();
    void processTask(const internal::Task& task);

    std::unique_ptr<internal::Scheduler> scheduler_;
    internal::EngineState state_;
    internal::EngineStats stats_;
    std::atomic<uint64_t> next_task_id_{1};
};

}  // namespace mylib

#endif  // SRC_CORE_ENGINE_H
