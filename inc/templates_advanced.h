/**
 * templates_advanced.h - 高级模板测试场景
 *
 * 覆盖场景：
 * - 独立函数模板
 * - 模板全特化
 * - 模板偏特化
 * - 变参模板 (C++11)
 * - 非类型模板参数
 * - 模板默认参数
 * - SFINAE (enable_if)
 * - 类型萃取 (type_traits)
 * - 模板模板参数
 */

#ifndef TEMPLATES_ADVANCED_H
#define TEMPLATES_ADVANCED_H

#include <string>
#include <vector>
#include <map>
#include <type_traits>
#include <utility>
#include <stdexcept>
#include <sstream>
#include <memory>
#include <array>

namespace tmpl {

// ============== 1. 独立函数模板 ==============

// 基本函数模板
template<typename T>
T maxValue(T a, T b) {
    return (a > b) ? a : b;
}

template<typename T>
T minValue(T a, T b) {
    return (a < b) ? a : b;
}

template<typename T>
void swap(T& a, T& b) {
    T temp = std::move(a);
    a = std::move(b);
    b = std::move(temp);
}

// 多类型参数
template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

template<typename T, typename U, typename V>
auto multiply3(T a, U b, V c) -> decltype(a * b * c) {
    return a * b * c;
}

// 带默认类型参数
template<typename T, typename Comparator = std::less<T>>
bool compare(const T& a, const T& b, Comparator comp = Comparator()) {
    return comp(a, b);
}

// ============== 2. 函数模板特化 ==============

// 主模板
template<typename T>
std::string toString(const T& value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

// 全特化: bool
template<>
std::string toString<bool>(const bool& value);

// 全特化: const char*
template<>
std::string toString<const char*>(const char* const& value);

// ============== 3. 类模板 + 特化 ==============

// 主模板
template<typename T>
class TypeInfo {
public:
    static std::string name() { return "unknown"; }
    static bool isPointer() { return false; }
    static bool isIntegral() { return std::is_integral<T>::value; }
    static bool isFloating() { return std::is_floating_point<T>::value; }
};

// 全特化: int
template<>
class TypeInfo<int> {
public:
    static std::string name() { return "int"; }
    static bool isPointer() { return false; }
    static bool isIntegral() { return true; }
    static bool isFloating() { return false; }
};

// 全特化: double
template<>
class TypeInfo<double> {
public:
    static std::string name() { return "double"; }
    static bool isPointer() { return false; }
    static bool isIntegral() { return false; }
    static bool isFloating() { return true; }
};

// 全特化: std::string
template<>
class TypeInfo<std::string> {
public:
    static std::string name() { return "string"; }
    static bool isPointer() { return false; }
    static bool isIntegral() { return false; }
    static bool isFloating() { return false; }
};

// 偏特化: 指针类型
template<typename T>
class TypeInfo<T*> {
public:
    static std::string name() { return TypeInfo<T>::name() + "*"; }
    static bool isPointer() { return true; }
    static bool isIntegral() { return false; }
    static bool isFloating() { return false; }
};

// 偏特化: 数组类型
template<typename T, size_t N>
class TypeInfo<T[N]> {
public:
    static std::string name() {
        return TypeInfo<T>::name() + "[" + std::to_string(N) + "]";
    }
    static bool isPointer() { return false; }
    static bool isIntegral() { return false; }
    static bool isFloating() { return false; }
    static size_t arraySize() { return N; }
};

// ============== 4. 非类型模板参数 ==============

// 固定大小数组
template<typename T, size_t N>
class FixedArray {
public:
    FixedArray() : size_(0) {}

    void push_back(const T& value) {
        if (size_ >= N) {
            throw std::out_of_range("Array is full");
        }
        data_[size_++] = value;
    }

    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    size_t size() const { return size_; }
    size_t capacity() const { return N; }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == N; }

    void clear() { size_ = 0; }

    // 迭代器支持
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

private:
    T data_[N];
    size_t size_;
};

// 编译期数值计算
template<int N>
struct Factorial {
    static constexpr int value = N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

template<int N>
struct Fibonacci {
    static constexpr int value = Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

template<>
struct Fibonacci<0> {
    static constexpr int value = 0;
};

template<>
struct Fibonacci<1> {
    static constexpr int value = 1;
};

// ============== 5. 变参模板 (C++11) ==============

// 变参函数模板: sum
template<typename T>
T sum(T value) {
    return value;
}

template<typename T, typename... Args>
T sum(T first, Args... rest) {
    return first + sum(rest...);
}

// 变参函数模板: count
template<typename... Args>
size_t countArgs(Args...) {
    return sizeof...(Args);
}

// 变参函数模板: print
template<typename T>
void printValues(std::ostream& os, const T& value) {
    os << value;
}

template<typename T, typename... Args>
void printValues(std::ostream& os, const T& first, const Args&... rest) {
    os << first << ", ";
    printValues(os, rest...);
}

// 变参类模板: Tuple 简化版
template<typename... Types>
class SimpleTuple;

template<>
class SimpleTuple<> {
public:
    static constexpr size_t size() { return 0; }
};

template<typename Head, typename... Tail>
class SimpleTuple<Head, Tail...> {
public:
    SimpleTuple() = default;

    SimpleTuple(const Head& head, const Tail&... tail)
        : head_(head), tail_(tail...) {}

    Head& head() { return head_; }
    const Head& head() const { return head_; }

    SimpleTuple<Tail...>& tail() { return tail_; }
    const SimpleTuple<Tail...>& tail() const { return tail_; }

    static constexpr size_t size() { return 1 + sizeof...(Tail); }

private:
    Head head_;
    SimpleTuple<Tail...> tail_;
};

// ============== 6. SFINAE / enable_if ==============

// 只接受整数类型
template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
doubleValue(T value) {
    return value * 2;
}

// 只接受浮点类型
template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
doubleValue(T value) {
    return value * 2.0;
}

// 检查是否有 size() 方法的特性
template<typename T, typename = void>
struct HasSizeMethod : std::false_type {};

template<typename T>
struct HasSizeMethod<T, std::void_t<decltype(std::declval<T>().size())>>
    : std::true_type {};

// 根据是否有 size() 方法选择实现
template<typename Container>
typename std::enable_if<HasSizeMethod<Container>::value, size_t>::type
getSize(const Container& c) {
    return c.size();
}

// 类型特征检查
template<typename T>
struct IsPointerLike {
    static constexpr bool value =
        std::is_pointer<T>::value ||
        std::is_same<T, std::nullptr_t>::value;
};

// ============== 7. 类型萃取辅助 ==============

// 移除引用和const
template<typename T>
struct RemoveRefConst {
    using type = typename std::remove_const<
        typename std::remove_reference<T>::type
    >::type;
};

template<typename T>
using RemoveRefConst_t = typename RemoveRefConst<T>::type;

// 条件类型选择
template<bool Condition, typename TrueType, typename FalseType>
struct Conditional {
    using type = TrueType;
};

template<typename TrueType, typename FalseType>
struct Conditional<false, TrueType, FalseType> {
    using type = FalseType;
};

template<bool Condition, typename TrueType, typename FalseType>
using Conditional_t = typename Conditional<Condition, TrueType, FalseType>::type;

// ============== 8. 模板模板参数 ==============

// 容器适配器
template<typename T, template<typename, typename> class Container = std::vector>
class Stack {
public:
    using container_type = Container<T, std::allocator<T>>;

    void push(const T& value) {
        container_.push_back(value);
    }

    void pop() {
        if (!empty()) {
            container_.pop_back();
        }
    }

    T& top() {
        return container_.back();
    }

    const T& top() const {
        return container_.back();
    }

    bool empty() const {
        return container_.empty();
    }

    size_t size() const {
        return container_.size();
    }

private:
    container_type container_;
};

// ============== 9. 工厂模板 ==============

template<typename T>
class Factory {
public:
    template<typename... Args>
    static T create(Args&&... args) {
        return T(std::forward<Args>(args)...);
    }

    template<typename... Args>
    static std::unique_ptr<T> createUnique(Args&&... args) {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename... Args>
    static std::shared_ptr<T> createShared(Args&&... args) {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
};

// ============== 10. 递归模板 ==============

// 编译期判断素数
template<int N, int D>
struct IsPrimeHelper {
    static constexpr bool value =
        (N % D != 0) && IsPrimeHelper<N, D - 1>::value;
};

template<int N>
struct IsPrimeHelper<N, 1> {
    static constexpr bool value = true;
};

template<int N>
struct IsPrime {
    static constexpr bool value = IsPrimeHelper<N, N - 1>::value;
};

template<>
struct IsPrime<0> {
    static constexpr bool value = false;
};

template<>
struct IsPrime<1> {
    static constexpr bool value = false;
};

template<>
struct IsPrime<2> {
    static constexpr bool value = true;
};

// ============== 11. 别名模板 (C++11) ==============

template<typename T>
using Vec = std::vector<T>;

template<typename K, typename V>
using Map = std::map<K, V>;

template<typename T, size_t N>
using Arr = std::array<T, N>;

// ============== 12. 包装器模板 ==============

template<typename T>
class Wrapper {
public:
    Wrapper() = default;
    explicit Wrapper(const T& value) : value_(value) {}
    explicit Wrapper(T&& value) : value_(std::move(value)) {}

    T& get() { return value_; }
    const T& get() const { return value_; }

    void set(const T& value) { value_ = value; }
    void set(T&& value) { value_ = std::move(value); }

    // 转发调用
    template<typename... Args>
    auto call(Args&&... args) -> decltype(value_(std::forward<Args>(args)...)) {
        return value_(std::forward<Args>(args)...);
    }

private:
    T value_;
};

}  // namespace tmpl

#endif  // TEMPLATES_ADVANCED_H
