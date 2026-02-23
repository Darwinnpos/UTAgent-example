/**
 * engine.cpp - 核心引擎实现
 *
 * 测试场景：
 * - 同目录引用 engine.h, internal.h
 * - 子目录引用 detail/scheduler.h
 * - 相对路径引用 ../utils/logger.h
 * - 相对路径引用 ../../common/constants.h
 * - 条件编译引用平台头文件
 */

#include "engine.h"                    // 同目录
#include "internal.h"                  // 同目录内部头文件
#include "detail/scheduler.h"          // 子目录

#include "../utils/logger.h"           // 上层跨模块引用

#include "../common/constants.h"    // 公共常量
#include "../common/macros.h"       // 公共宏

// 条件编译平台头文件
#if MYLIB_PLATFORM_LINUX
#include "../common/platform/linux.h"
#elif MYLIB_PLATFORM_WINDOWS
#include "../common/platform/windows.h"
#endif

namespace mylib {

// ============== 静态单例 ==============

static Engine* g_engine_instance = nullptr;

Engine& Engine::instance() {
    if (!g_engine_instance) {
        static Engine instance;
        g_engine_instance = &instance;
    }
    return *g_engine_instance;
}

// ============== 构造/析构 ==============

Engine::Engine()
    : scheduler_(std::make_unique<internal::Scheduler>())
    , state_(internal::EngineState::Uninitialized) {

    Logger::instance().debug("Engine created");
}

Engine::~Engine() {
    if (state_ != internal::EngineState::Uninitialized &&
        state_ != internal::EngineState::Stopped) {
        shutdown();
    }
    Logger::instance().debug("Engine destroyed");
}

// ============== 生命周期管理 ==============

bool Engine::initialize() {
    if (state_ != internal::EngineState::Uninitialized) {
        Logger::instance().warning("Engine already initialized");
        return false;
    }

    state_ = internal::EngineState::Initializing;
    Logger::instance().info("Engine initializing...");

    // 初始化调度器
    if (!scheduler_->initialize()) {
        state_ = internal::EngineState::Error;
        Logger::instance().error("Failed to initialize scheduler");
        return false;
    }

    state_ = internal::EngineState::Running;
    Logger::instance().info("Engine initialized successfully");
    return true;
}

void Engine::shutdown() {
    if (state_ == internal::EngineState::Uninitialized ||
        state_ == internal::EngineState::Stopped) {
        return;
    }

    state_ = internal::EngineState::Stopping;
    Logger::instance().info("Engine shutting down...");

    scheduler_->shutdown();

    state_ = internal::EngineState::Stopped;
    Logger::instance().info("Engine stopped");
}

bool Engine::isRunning() const {
    return state_ == internal::EngineState::Running;
}

// ============== 状态查询 ==============

internal::EngineState Engine::getState() const {
    return state_;
}

std::string Engine::getStateString() const {
    return internal::stateToString(state_);
}

// ============== 任务管理 ==============

uint64_t Engine::scheduleTask(std::function<void()> callback,
                               internal::TaskType type,
                               internal::TaskPriority priority) {
    if (!isRunning()) {
        Logger::instance().error("Cannot schedule task: engine not running");
        return 0;
    }

    internal::Task task;
    task.id = next_task_id_++;
    task.type = type;
    task.priority = priority;
    task.scheduled_time_ms = internal::getCurrentTimeMs();
    task.interval_ms = 0;
    task.callback = std::move(callback);

    scheduler_->addTask(std::move(task));
    return task.id;
}

uint64_t Engine::scheduleDelayed(std::function<void()> callback,
                                  uint64_t delay_ms,
                                  internal::TaskPriority priority) {
    if (!isRunning()) {
        return 0;
    }

    internal::Task task;
    task.id = next_task_id_++;
    task.type = internal::TaskType::Deferred;
    task.priority = priority;
    task.scheduled_time_ms = internal::getCurrentTimeMs() + delay_ms;
    task.interval_ms = 0;
    task.callback = std::move(callback);

    scheduler_->addTask(std::move(task));
    return task.id;
}

uint64_t Engine::schedulePeriodic(std::function<void()> callback,
                                   uint64_t interval_ms,
                                   internal::TaskPriority priority) {
    if (!isRunning()) {
        return 0;
    }

    internal::Task task;
    task.id = next_task_id_++;
    task.type = internal::TaskType::Periodic;
    task.priority = priority;
    task.scheduled_time_ms = internal::getCurrentTimeMs();
    task.interval_ms = interval_ms;
    task.callback = std::move(callback);

    scheduler_->addTask(std::move(task));
    return task.id;
}

bool Engine::cancelTask(uint64_t task_id) {
    return scheduler_->cancelTask(task_id);
}

// ============== 统计信息 ==============

const internal::EngineStats& Engine::getStats() const {
    return stats_;
}

void Engine::resetStats() {
    stats_.reset();
}

// ============== 私有方法 ==============

void Engine::run() {
    while (isRunning()) {
        auto task = scheduler_->getNextTask();
        if (task) {
            processTask(*task);
        }
    }
}

void Engine::processTask(const internal::Task& task) {
    try {
        task.callback();
        stats_.tasks_executed++;
    } catch (const std::exception& e) {
        stats_.tasks_failed++;
        Logger::instance().error("Task failed: " + std::string(e.what()));
    }
}

}  // namespace mylib
