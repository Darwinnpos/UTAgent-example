/**
 * macros.h - 公共宏定义
 *
 * 测试场景：宏定义头文件，条件编译
 */

#ifndef COMMON_MACROS_H
#define COMMON_MACROS_H

// ============== 平台检测 ==============

#if defined(_WIN32) || defined(_WIN64)
    #define MYLIB_PLATFORM_WINDOWS 1
    #define MYLIB_PLATFORM_LINUX 0
#elif defined(__linux__)
    #define MYLIB_PLATFORM_WINDOWS 0
    #define MYLIB_PLATFORM_LINUX 1
#else
    #define MYLIB_PLATFORM_WINDOWS 0
    #define MYLIB_PLATFORM_LINUX 0
#endif

// ============== 导出/导入宏 ==============

#if MYLIB_PLATFORM_WINDOWS
    #ifdef MYLIB_EXPORTS
        #define MYLIB_API __declspec(dllexport)
    #else
        #define MYLIB_API __declspec(dllimport)
    #endif
#else
    #define MYLIB_API __attribute__((visibility("default")))
#endif

// ============== 调试宏 ==============

#ifdef NDEBUG
    #define MYLIB_DEBUG 0
#else
    #define MYLIB_DEBUG 1
#endif

#if MYLIB_DEBUG
    #include <cassert>
    #define MYLIB_ASSERT(expr) assert(expr)
    #define MYLIB_DEBUG_LOG(msg) do { /* debug log */ } while(0)
#else
    #define MYLIB_ASSERT(expr) ((void)0)
    #define MYLIB_DEBUG_LOG(msg) ((void)0)
#endif

// ============== 实用宏 ==============

#define MYLIB_UNUSED(x) ((void)(x))

#define MYLIB_STRINGIFY(x) #x
#define MYLIB_CONCAT(a, b) a##b

#define MYLIB_ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// 禁用拷贝
#define MYLIB_DISALLOW_COPY(ClassName) \
    ClassName(const ClassName&) = delete; \
    ClassName& operator=(const ClassName&) = delete

// 禁用移动
#define MYLIB_DISALLOW_MOVE(ClassName) \
    ClassName(ClassName&&) = delete; \
    ClassName& operator=(ClassName&&) = delete

// 禁用拷贝和移动
#define MYLIB_DISALLOW_COPY_AND_MOVE(ClassName) \
    MYLIB_DISALLOW_COPY(ClassName); \
    MYLIB_DISALLOW_MOVE(ClassName)

// ============== 编译器特性 ==============

#if __cplusplus >= 201703L
    #define MYLIB_NODISCARD [[nodiscard]]
    #define MYLIB_MAYBE_UNUSED [[maybe_unused]]
    #define MYLIB_FALLTHROUGH [[fallthrough]]
#else
    #define MYLIB_NODISCARD
    #define MYLIB_MAYBE_UNUSED
    #define MYLIB_FALLTHROUGH
#endif

#endif  // COMMON_MACROS_H
