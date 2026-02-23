/**
 * operators.h - 运算符重载测试场景
 *
 * 覆盖场景：
 * - 比较运算符 (==, !=, <, >, <=, >=)
 * - 算术运算符 (+, -, *, /, %)
 * - 复合赋值运算符 (+=, -=, *=, /=)
 * - 递增递减运算符 (++, --)
 * - 流运算符 (<<, >>)
 * - 函数调用运算符 ()
 * - 类型转换运算符
 * - 友元运算符
 * - 解引用运算符 (*, ->)
 */

#ifndef OPERATORS_H
#define OPERATORS_H

#include <string>
#include <iostream>
#include <functional>
#include <memory>

namespace ops {

// ============== 1. Fraction - 分数类 (完整算术运算符) ==============

class Fraction {
public:
    Fraction(int numerator = 0, int denominator = 1);

    // Getters
    int numerator() const { return num_; }
    int denominator() const { return den_; }

    // 算术运算符 (成员函数)
    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;
    Fraction operator-() const;  // 一元负号

    // 复合赋值运算符
    Fraction& operator+=(const Fraction& other);
    Fraction& operator-=(const Fraction& other);
    Fraction& operator*=(const Fraction& other);
    Fraction& operator/=(const Fraction& other);

    // 递增递减
    Fraction& operator++();    // 前置++
    Fraction operator++(int);  // 后置++
    Fraction& operator--();    // 前置--
    Fraction operator--(int);  // 后置--

    // 比较运算符
    bool operator==(const Fraction& other) const;
    bool operator!=(const Fraction& other) const;
    bool operator<(const Fraction& other) const;
    bool operator>(const Fraction& other) const;
    bool operator<=(const Fraction& other) const;
    bool operator>=(const Fraction& other) const;

    // 类型转换运算符
    explicit operator double() const;
    explicit operator bool() const;

    // 友元流运算符
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f);
    friend std::istream& operator>>(std::istream& is, Fraction& f);

    // 转换为字符串
    std::string toString() const;

private:
    int num_;
    int den_;

    void normalize();
    static int gcd(int a, int b);
};

// ============== 2. Vector2D - 2D向量 (友元运算符) ==============

class Vector2D {
public:
    Vector2D(double x = 0, double y = 0) : x_(x), y_(y) {}

    double x() const { return x_; }
    double y() const { return y_; }
    void setX(double x) { x_ = x; }
    void setY(double y) { y_ = y; }

    // 成员运算符
    Vector2D operator+(const Vector2D& other) const;
    Vector2D operator-(const Vector2D& other) const;
    Vector2D operator-() const;  // 一元负号

    Vector2D& operator+=(const Vector2D& other);
    Vector2D& operator-=(const Vector2D& other);

    // 数乘 (成员)
    Vector2D operator*(double scalar) const;
    Vector2D operator/(double scalar) const;
    Vector2D& operator*=(double scalar);
    Vector2D& operator/=(double scalar);

    // 点积 (使用 * 重载)
    double dot(const Vector2D& other) const;

    // 比较
    bool operator==(const Vector2D& other) const;
    bool operator!=(const Vector2D& other) const;

    // 长度
    double length() const;
    double lengthSquared() const;
    Vector2D normalized() const;

    // 友元：数乘 (标量在前)
    friend Vector2D operator*(double scalar, const Vector2D& v);

    // 友元：流运算符
    friend std::ostream& operator<<(std::ostream& os, const Vector2D& v);

private:
    double x_;
    double y_;
};

// ============== 3. SmartInt - 演示函数调用运算符 ==============

class SmartInt {
public:
    SmartInt(int value = 0) : value_(value) {}

    // 函数调用运算符 - 多种重载
    int operator()() const { return value_; }
    int operator()(int offset) const { return value_ + offset; }
    int operator()(int multiplier, int offset) const { return value_ * multiplier + offset; }

    // 获取/设置
    int getValue() const { return value_; }
    void setValue(int v) { value_ = v; }

private:
    int value_;
};

// ============== 4. Functor - 函数对象 ==============

// 一元函数对象
class Negate {
public:
    int operator()(int x) const { return -x; }
};

class Square {
public:
    int operator()(int x) const { return x * x; }
};

// 二元函数对象
class Add {
public:
    int operator()(int a, int b) const { return a + b; }
};

class Multiply {
public:
    int operator()(int a, int b) const { return a * b; }
};

// 带状态的函数对象
class Accumulator {
public:
    Accumulator(int initial = 0) : sum_(initial) {}

    int operator()(int value) {
        sum_ += value;
        return sum_;
    }

    int getSum() const { return sum_; }
    void reset(int initial = 0) { sum_ = initial; }

private:
    int sum_;
};

// 谓词函数对象
class IsPositive {
public:
    bool operator()(int x) const { return x > 0; }
};

class IsInRange {
public:
    IsInRange(int min, int max) : min_(min), max_(max) {}
    bool operator()(int x) const { return x >= min_ && x <= max_; }

private:
    int min_;
    int max_;
};

// ============== 5. SmartPointer - 解引用运算符 ==============

template<typename T>
class SmartPointer {
public:
    explicit SmartPointer(T* ptr = nullptr) : ptr_(ptr) {}

    ~SmartPointer() { delete ptr_; }

    // 禁用拷贝
    SmartPointer(const SmartPointer&) = delete;
    SmartPointer& operator=(const SmartPointer&) = delete;

    // 移动
    SmartPointer(SmartPointer&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    SmartPointer& operator=(SmartPointer&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    // 解引用运算符
    T& operator*() { return *ptr_; }
    const T& operator*() const { return *ptr_; }

    T* operator->() { return ptr_; }
    const T* operator->() const { return ptr_; }

    // bool 转换
    explicit operator bool() const { return ptr_ != nullptr; }

    // 获取原始指针
    T* get() { return ptr_; }
    const T* get() const { return ptr_; }

    // 释放所有权
    T* release() {
        T* temp = ptr_;
        ptr_ = nullptr;
        return temp;
    }

    // 重置
    void reset(T* ptr = nullptr) {
        delete ptr_;
        ptr_ = ptr;
    }

private:
    T* ptr_;
};

// ============== 6. Matrix2x2 - 矩阵运算符 ==============

class Matrix2x2 {
public:
    Matrix2x2();
    Matrix2x2(double a, double b, double c, double d);

    // 元素访问
    double& operator()(int row, int col);
    const double& operator()(int row, int col) const;

    // 矩阵运算
    Matrix2x2 operator+(const Matrix2x2& other) const;
    Matrix2x2 operator-(const Matrix2x2& other) const;
    Matrix2x2 operator*(const Matrix2x2& other) const;
    Matrix2x2 operator*(double scalar) const;

    Matrix2x2& operator+=(const Matrix2x2& other);
    Matrix2x2& operator-=(const Matrix2x2& other);
    Matrix2x2& operator*=(const Matrix2x2& other);
    Matrix2x2& operator*=(double scalar);

    // 比较
    bool operator==(const Matrix2x2& other) const;
    bool operator!=(const Matrix2x2& other) const;

    // 特殊操作
    Matrix2x2 transpose() const;
    double determinant() const;
    Matrix2x2 inverse() const;

    // 单位矩阵
    static Matrix2x2 identity();

    // 友元
    friend Matrix2x2 operator*(double scalar, const Matrix2x2& m);
    friend std::ostream& operator<<(std::ostream& os, const Matrix2x2& m);

private:
    double data_[2][2];
};

// ============== 7. String - 自定义字符串类 ==============

class String {
public:
    String();
    String(const char* str);
    String(const String& other);
    String(String&& other) noexcept;
    ~String();

    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    String& operator=(const char* str);

    // 索引
    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    // 连接
    String operator+(const String& other) const;
    String operator+(const char* str) const;
    String& operator+=(const String& other);
    String& operator+=(const char* str);
    String& operator+=(char c);

    // 比较
    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;
    bool operator<(const String& other) const;
    bool operator>(const String& other) const;
    bool operator<=(const String& other) const;
    bool operator>=(const String& other) const;

    // 类型转换
    explicit operator bool() const { return length_ > 0; }
    const char* c_str() const { return data_; }

    // 信息
    size_t length() const { return length_; }
    bool empty() const { return length_ == 0; }

    // 友元
    friend String operator+(const char* lhs, const String& rhs);
    friend std::ostream& operator<<(std::ostream& os, const String& s);
    friend std::istream& operator>>(std::istream& is, String& s);

private:
    char* data_;
    size_t length_;
    size_t capacity_;

    void grow(size_t newCapacity);
};

// ============== 8. Optional - 简化版optional (bool转换) ==============

template<typename T>
class Optional {
public:
    Optional() : hasValue_(false) {}

    Optional(const T& value) : hasValue_(true), value_(value) {}

    Optional(T&& value) : hasValue_(true), value_(std::move(value)) {}

    // 检查有无值
    explicit operator bool() const { return hasValue_; }
    bool hasValue() const { return hasValue_; }

    // 获取值
    T& value() {
        if (!hasValue_) throw std::runtime_error("No value");
        return value_;
    }

    const T& value() const {
        if (!hasValue_) throw std::runtime_error("No value");
        return value_;
    }

    T valueOr(const T& defaultValue) const {
        return hasValue_ ? value_ : defaultValue;
    }

    // 解引用
    T& operator*() { return value(); }
    const T& operator*() const { return value(); }

    T* operator->() { return &value(); }
    const T* operator->() const { return &value(); }

    // 比较
    bool operator==(const Optional& other) const {
        if (hasValue_ != other.hasValue_) return false;
        if (!hasValue_) return true;
        return value_ == other.value_;
    }

    bool operator!=(const Optional& other) const {
        return !(*this == other);
    }

private:
    bool hasValue_;
    T value_;
};

// ============== 9. Comparator - 用于排序的比较器 ==============

template<typename T>
class LessComparator {
public:
    bool operator()(const T& a, const T& b) const {
        return a < b;
    }
};

template<typename T>
class GreaterComparator {
public:
    bool operator()(const T& a, const T& b) const {
        return a > b;
    }
};

template<typename T, typename KeyExtractor>
class KeyComparator {
public:
    explicit KeyComparator(KeyExtractor extractor) : extractor_(extractor) {}

    bool operator()(const T& a, const T& b) const {
        return extractor_(a) < extractor_(b);
    }

private:
    KeyExtractor extractor_;
};

}  // namespace ops

#endif  // OPERATORS_H
