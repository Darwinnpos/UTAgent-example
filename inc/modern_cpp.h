/**
 * modern_cpp.h - C++11/14/17 现代特性测试场景
 *
 * 覆盖场景：
 * - 移动语义 (右值引用、std::move)
 * - 拷贝控制 (Rule of 5)
 * - noexcept 规范
 * - constexpr 函数和变量
 * - enum class 强类型枚举
 * - static 成员函数和变量
 * - auto / decltype
 * - std::optional (C++17)
 * - 结构化绑定支持 (C++17)
 */

#ifndef MODERN_CPP_H
#define MODERN_CPP_H

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <utility>
#include <functional>

namespace modern {

// ============== 1. enum class 强类型枚举 ==============

enum class Color {
    Red,
    Green,
    Blue,
    Yellow
};

enum class LogLevel : int {
    Debug = 0,
    Info = 1,
    Warning = 2,
    Error = 3,
    Fatal = 4
};

// 带位标志的枚举
enum class Permission : unsigned int {
    None = 0,
    Read = 1,
    Write = 2,
    Execute = 4,
    All = Read | Write | Execute
};

// 枚举工具函数
std::string colorToString(Color c);
Color stringToColor(const std::string& s);
bool hasPermission(Permission perms, Permission check);
Permission operator|(Permission a, Permission b);
Permission operator&(Permission a, Permission b);

// ============== 2. constexpr 编译期计算 ==============

constexpr int BUFFER_SIZE = 1024;
constexpr double PI = 3.14159265358979323846;

constexpr int constexprFactorial(int n) {
    return (n <= 1) ? 1 : n * constexprFactorial(n - 1);
}

constexpr int constexprFibonacci(int n) {
    return (n <= 1) ? n : constexprFibonacci(n - 1) + constexprFibonacci(n - 2);
}

constexpr bool constexprIsPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// constexpr 类
class ConstexprPoint {
public:
    constexpr ConstexprPoint(double x = 0, double y = 0) : x_(x), y_(y) {}
    constexpr double x() const { return x_; }
    constexpr double y() const { return y_; }
    constexpr double distanceSquared(const ConstexprPoint& other) const {
        double dx = x_ - other.x_;
        double dy = y_ - other.y_;
        return dx * dx + dy * dy;
    }
private:
    double x_;
    double y_;
};

// ============== 3. 移动语义和拷贝控制 (Rule of 5) ==============

/**
 * Buffer - 演示完整的 Rule of 5
 * - 默认构造
 * - 拷贝构造
 * - 拷贝赋值
 * - 移动构造
 * - 移动赋值
 * - 析构
 */
class Buffer {
public:
    // 默认构造
    Buffer();

    // 带参构造
    explicit Buffer(size_t size);

    // 拷贝构造
    Buffer(const Buffer& other);

    // 移动构造
    Buffer(Buffer&& other) noexcept;

    // 拷贝赋值
    Buffer& operator=(const Buffer& other);

    // 移动赋值
    Buffer& operator=(Buffer&& other) noexcept;

    // 析构
    ~Buffer();

    // 访问
    size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    char* data() noexcept { return data_; }
    const char* data() const noexcept { return data_; }

    // 元素访问
    char& operator[](size_t index);
    const char& operator[](size_t index) const;
    char& at(size_t index);
    const char& at(size_t index) const;

    // 修改
    void resize(size_t newSize);
    void clear() noexcept;
    void fill(char value) noexcept;

    // 交换
    void swap(Buffer& other) noexcept;

    // 静态计数器
    static int instanceCount() noexcept { return instanceCount_; }
    static int copyCount() noexcept { return copyCount_; }
    static int moveCount() noexcept { return moveCount_; }
    static void resetCounters() noexcept;

private:
    char* data_;
    size_t size_;
    size_t capacity_;

    static int instanceCount_;
    static int copyCount_;
    static int moveCount_;
};

// ============== 4. noexcept 规范 ==============

/**
 * SafeValue - 演示 noexcept 用法
 */
class SafeValue {
public:
    SafeValue() noexcept : value_(0) {}
    explicit SafeValue(int v) noexcept : value_(v) {}

    // noexcept 移动操作
    SafeValue(SafeValue&& other) noexcept : value_(other.value_) {
        other.value_ = 0;
    }

    SafeValue& operator=(SafeValue&& other) noexcept {
        if (this != &other) {
            value_ = other.value_;
            other.value_ = 0;
        }
        return *this;
    }

    // 条件 noexcept
    void setValue(int v) noexcept(noexcept(v + 1)) { value_ = v; }
    int getValue() const noexcept { return value_; }

    // noexcept 交换
    void swap(SafeValue& other) noexcept {
        int temp = value_;
        value_ = other.value_;
        other.value_ = temp;
    }

private:
    int value_;
};

// noexcept 检测
template<typename T>
constexpr bool isNothrowMoveConstructible() {
    return std::is_nothrow_move_constructible<T>::value;
}

// ============== 5. static 成员 ==============

/**
 * Counter - 演示静态成员
 */
class Counter {
public:
    Counter();
    Counter(const std::string& name);
    ~Counter();

    void increment();
    void decrement();
    int value() const { return value_; }
    const std::string& name() const { return name_; }

    // 静态成员函数
    static int totalInstances() { return totalInstances_; }
    static int totalIncrements() { return totalIncrements_; }
    static void resetGlobalStats();

    // 静态工厂方法
    static Counter createNamed(const std::string& prefix, int id);
    static std::unique_ptr<Counter> createUnique(const std::string& name);

private:
    int value_;
    std::string name_;

    // 静态成员变量
    static int totalInstances_;
    static int totalIncrements_;
    static const int MAX_VALUE = 1000000;
};

// ============== 6. std::optional (C++17) ==============

/**
 * OptionalDemo - 演示 std::optional 使用
 */
class OptionalDemo {
public:
    // 返回 optional
    static std::optional<int> parseInt(const std::string& s);
    static std::optional<double> parseDouble(const std::string& s);
    static std::optional<std::string> getEnvVar(const std::string& name);

    // optional 参数
    void setConfig(const std::string& key, std::optional<std::string> value = std::nullopt);
    std::optional<std::string> getConfig(const std::string& key) const;

    // optional 成员
    void setName(const std::string& name) { name_ = name; }
    void clearName() { name_ = std::nullopt; }
    std::optional<std::string> getName() const { return name_; }
    bool hasName() const { return name_.has_value(); }

private:
    std::optional<std::string> name_;
    std::vector<std::pair<std::string, std::optional<std::string>>> config_;
};

// ============== 7. auto 和 decltype ==============

/**
 * TypeDeduction - 演示类型推导
 */
class TypeDeduction {
public:
    // auto 返回类型
    auto getValues() const -> const std::vector<int>&;
    auto getValuesCopy() const -> std::vector<int>;

    // decltype 使用
    template<typename T, typename U>
    auto add(T a, U b) -> decltype(a + b) {
        return a + b;
    }

    void addValue(int v) { values_.push_back(v); }

private:
    std::vector<int> values_;
};

// ============== 8. 结构化绑定支持 (C++17) ==============

/**
 * 返回多值的结构体
 */
struct Result {
    bool success;
    int value;
    std::string message;
};

struct MinMax {
    int min;
    int max;
};

// 返回可用于结构化绑定的类型
Result computeResult(int input);
MinMax findMinMax(const std::vector<int>& values);
std::pair<bool, std::string> validateInput(const std::string& input);
std::tuple<int, double, std::string> getMultipleValues();

// ============== 9. 禁用拷贝 ==============

/**
 * NonCopyable - 不可拷贝类
 */
class NonCopyable {
public:
    NonCopyable() = default;
    NonCopyable(int value) : value_(value) {}

    // 禁用拷贝
    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;

    // 允许移动
    NonCopyable(NonCopyable&&) = default;
    NonCopyable& operator=(NonCopyable&&) = default;

    int getValue() const { return value_; }

private:
    int value_ = 0;
};

/**
 * Singleton - 单例模式 (不可拷贝)
 */
class Singleton {
public:
    // 获取实例
    static Singleton& getInstance();

    // 禁用拷贝和移动
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    Singleton(Singleton&&) = delete;
    Singleton& operator=(Singleton&&) = delete;

    void setValue(int v) { value_ = v; }
    int getValue() const { return value_; }

private:
    Singleton() = default;
    int value_ = 0;
};

// ============== 10. final 关键字 ==============

class Base {
public:
    virtual ~Base() = default;
    virtual void process() = 0;
    virtual int calculate(int x) { return x; }
};

class Derived : public Base {
public:
    void process() override;
    int calculate(int x) final;  // 禁止再覆盖
};

class FinalClass final : public Base {
public:
    void process() override;
};

// ============== 11. 委托构造函数 ==============

class DelegatingCtor {
public:
    DelegatingCtor() : DelegatingCtor(0, "") {}
    DelegatingCtor(int value) : DelegatingCtor(value, "") {}
    DelegatingCtor(const std::string& name) : DelegatingCtor(0, name) {}
    DelegatingCtor(int value, const std::string& name);

    int getValue() const { return value_; }
    const std::string& getName() const { return name_; }

private:
    int value_;
    std::string name_;
};

// ============== 12. 继承构造函数 ==============

class BaseWithCtors {
public:
    BaseWithCtors() : value_(0) {}
    explicit BaseWithCtors(int v) : value_(v) {}
    BaseWithCtors(int v, const std::string& s) : value_(v), str_(s) {}

    int getValue() const { return value_; }
    const std::string& getString() const { return str_; }

protected:
    int value_;
    std::string str_;
};

class DerivedWithCtors : public BaseWithCtors {
public:
    using BaseWithCtors::BaseWithCtors;  // 继承所有构造函数

    void setExtra(double d) { extra_ = d; }
    double getExtra() const { return extra_; }

private:
    double extra_ = 0.0;
};

}  // namespace modern

#endif  // MODERN_CPP_H
