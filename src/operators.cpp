/**
 * operators.cpp - 运算符重载实现
 */

#include "operators.h"
#include <cmath>
#include <stdexcept>
#include <cstring>
#include <sstream>
#include <iomanip>

namespace ops {

// ============== Fraction ==============

Fraction::Fraction(int numerator, int denominator)
    : num_(numerator), den_(denominator) {
    if (denominator == 0) {
        throw std::invalid_argument("Denominator cannot be zero");
    }
    normalize();
}

int Fraction::gcd(int a, int b) {
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

void Fraction::normalize() {
    if (den_ < 0) {
        num_ = -num_;
        den_ = -den_;
    }
    int g = gcd(num_, den_);
    if (g > 1) {
        num_ /= g;
        den_ /= g;
    }
}

Fraction Fraction::operator+(const Fraction& other) const {
    return Fraction(num_ * other.den_ + other.num_ * den_, den_ * other.den_);
}

Fraction Fraction::operator-(const Fraction& other) const {
    return Fraction(num_ * other.den_ - other.num_ * den_, den_ * other.den_);
}

Fraction Fraction::operator*(const Fraction& other) const {
    return Fraction(num_ * other.num_, den_ * other.den_);
}

Fraction Fraction::operator/(const Fraction& other) const {
    if (other.num_ == 0) {
        throw std::invalid_argument("Division by zero fraction");
    }
    return Fraction(num_ * other.den_, den_ * other.num_);
}

Fraction Fraction::operator-() const {
    return Fraction(-num_, den_);
}

Fraction& Fraction::operator+=(const Fraction& other) {
    *this = *this + other;
    return *this;
}

Fraction& Fraction::operator-=(const Fraction& other) {
    *this = *this - other;
    return *this;
}

Fraction& Fraction::operator*=(const Fraction& other) {
    *this = *this * other;
    return *this;
}

Fraction& Fraction::operator/=(const Fraction& other) {
    *this = *this / other;
    return *this;
}

Fraction& Fraction::operator++() {
    num_ += den_;
    return *this;
}

Fraction Fraction::operator++(int) {
    Fraction temp = *this;
    ++(*this);
    return temp;
}

Fraction& Fraction::operator--() {
    num_ -= den_;
    return *this;
}

Fraction Fraction::operator--(int) {
    Fraction temp = *this;
    --(*this);
    return temp;
}

bool Fraction::operator==(const Fraction& other) const {
    return num_ == other.num_ && den_ == other.den_;
}

bool Fraction::operator!=(const Fraction& other) const {
    return !(*this == other);
}

bool Fraction::operator<(const Fraction& other) const {
    return num_ * other.den_ < other.num_ * den_;
}

bool Fraction::operator>(const Fraction& other) const {
    return other < *this;
}

bool Fraction::operator<=(const Fraction& other) const {
    return !(other < *this);
}

bool Fraction::operator>=(const Fraction& other) const {
    return !(*this < other);
}

Fraction::operator double() const {
    return static_cast<double>(num_) / den_;
}

Fraction::operator bool() const {
    return num_ != 0;
}

std::string Fraction::toString() const {
    if (den_ == 1) {
        return std::to_string(num_);
    }
    return std::to_string(num_) + "/" + std::to_string(den_);
}

std::ostream& operator<<(std::ostream& os, const Fraction& f) {
    return os << f.toString();
}

std::istream& operator>>(std::istream& is, Fraction& f) {
    int num, den = 1;
    char slash;
    is >> num;
    if (is.peek() == '/') {
        is >> slash >> den;
    }
    f = Fraction(num, den);
    return is;
}

// ============== Vector2D ==============

Vector2D Vector2D::operator+(const Vector2D& other) const {
    return Vector2D(x_ + other.x_, y_ + other.y_);
}

Vector2D Vector2D::operator-(const Vector2D& other) const {
    return Vector2D(x_ - other.x_, y_ - other.y_);
}

Vector2D Vector2D::operator-() const {
    return Vector2D(-x_, -y_);
}

Vector2D& Vector2D::operator+=(const Vector2D& other) {
    x_ += other.x_;
    y_ += other.y_;
    return *this;
}

Vector2D& Vector2D::operator-=(const Vector2D& other) {
    x_ -= other.x_;
    y_ -= other.y_;
    return *this;
}

Vector2D Vector2D::operator*(double scalar) const {
    return Vector2D(x_ * scalar, y_ * scalar);
}

Vector2D Vector2D::operator/(double scalar) const {
    if (std::abs(scalar) < 1e-10) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector2D(x_ / scalar, y_ / scalar);
}

Vector2D& Vector2D::operator*=(double scalar) {
    x_ *= scalar;
    y_ *= scalar;
    return *this;
}

Vector2D& Vector2D::operator/=(double scalar) {
    if (std::abs(scalar) < 1e-10) {
        throw std::invalid_argument("Division by zero");
    }
    x_ /= scalar;
    y_ /= scalar;
    return *this;
}

double Vector2D::dot(const Vector2D& other) const {
    return x_ * other.x_ + y_ * other.y_;
}

bool Vector2D::operator==(const Vector2D& other) const {
    const double eps = 1e-9;
    return std::abs(x_ - other.x_) < eps && std::abs(y_ - other.y_) < eps;
}

bool Vector2D::operator!=(const Vector2D& other) const {
    return !(*this == other);
}

double Vector2D::length() const {
    return std::sqrt(x_ * x_ + y_ * y_);
}

double Vector2D::lengthSquared() const {
    return x_ * x_ + y_ * y_;
}

Vector2D Vector2D::normalized() const {
    double len = length();
    if (len < 1e-10) {
        throw std::runtime_error("Cannot normalize zero vector");
    }
    return *this / len;
}

Vector2D operator*(double scalar, const Vector2D& v) {
    return v * scalar;
}

std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    return os << "(" << v.x_ << ", " << v.y_ << ")";
}

// ============== Matrix2x2 ==============

Matrix2x2::Matrix2x2() {
    data_[0][0] = data_[0][1] = data_[1][0] = data_[1][1] = 0;
}

Matrix2x2::Matrix2x2(double a, double b, double c, double d) {
    data_[0][0] = a;
    data_[0][1] = b;
    data_[1][0] = c;
    data_[1][1] = d;
}

double& Matrix2x2::operator()(int row, int col) {
    if (row < 0 || row >= 2 || col < 0 || col >= 2) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[row][col];
}

const double& Matrix2x2::operator()(int row, int col) const {
    if (row < 0 || row >= 2 || col < 0 || col >= 2) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[row][col];
}

Matrix2x2 Matrix2x2::operator+(const Matrix2x2& other) const {
    return Matrix2x2(
        data_[0][0] + other.data_[0][0],
        data_[0][1] + other.data_[0][1],
        data_[1][0] + other.data_[1][0],
        data_[1][1] + other.data_[1][1]
    );
}

Matrix2x2 Matrix2x2::operator-(const Matrix2x2& other) const {
    return Matrix2x2(
        data_[0][0] - other.data_[0][0],
        data_[0][1] - other.data_[0][1],
        data_[1][0] - other.data_[1][0],
        data_[1][1] - other.data_[1][1]
    );
}

Matrix2x2 Matrix2x2::operator*(const Matrix2x2& other) const {
    return Matrix2x2(
        data_[0][0] * other.data_[0][0] + data_[0][1] * other.data_[1][0],
        data_[0][0] * other.data_[0][1] + data_[0][1] * other.data_[1][1],
        data_[1][0] * other.data_[0][0] + data_[1][1] * other.data_[1][0],
        data_[1][0] * other.data_[0][1] + data_[1][1] * other.data_[1][1]
    );
}

Matrix2x2 Matrix2x2::operator*(double scalar) const {
    return Matrix2x2(
        data_[0][0] * scalar,
        data_[0][1] * scalar,
        data_[1][0] * scalar,
        data_[1][1] * scalar
    );
}

Matrix2x2& Matrix2x2::operator+=(const Matrix2x2& other) {
    *this = *this + other;
    return *this;
}

Matrix2x2& Matrix2x2::operator-=(const Matrix2x2& other) {
    *this = *this - other;
    return *this;
}

Matrix2x2& Matrix2x2::operator*=(const Matrix2x2& other) {
    *this = *this * other;
    return *this;
}

Matrix2x2& Matrix2x2::operator*=(double scalar) {
    *this = *this * scalar;
    return *this;
}

bool Matrix2x2::operator==(const Matrix2x2& other) const {
    const double eps = 1e-9;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (std::abs(data_[i][j] - other.data_[i][j]) >= eps) {
                return false;
            }
        }
    }
    return true;
}

bool Matrix2x2::operator!=(const Matrix2x2& other) const {
    return !(*this == other);
}

Matrix2x2 Matrix2x2::transpose() const {
    return Matrix2x2(data_[0][0], data_[1][0], data_[0][1], data_[1][1]);
}

double Matrix2x2::determinant() const {
    return data_[0][0] * data_[1][1] - data_[0][1] * data_[1][0];
}

Matrix2x2 Matrix2x2::inverse() const {
    double det = determinant();
    if (std::abs(det) < 1e-10) {
        throw std::runtime_error("Matrix is singular");
    }
    return Matrix2x2(
        data_[1][1] / det,
        -data_[0][1] / det,
        -data_[1][0] / det,
        data_[0][0] / det
    );
}

Matrix2x2 Matrix2x2::identity() {
    return Matrix2x2(1, 0, 0, 1);
}

Matrix2x2 operator*(double scalar, const Matrix2x2& m) {
    return m * scalar;
}

std::ostream& operator<<(std::ostream& os, const Matrix2x2& m) {
    os << "[" << m.data_[0][0] << ", " << m.data_[0][1] << "; "
       << m.data_[1][0] << ", " << m.data_[1][1] << "]";
    return os;
}

// ============== String ==============

String::String() : data_(nullptr), length_(0), capacity_(0) {
    data_ = new char[1];
    data_[0] = '\0';
}

String::String(const char* str) : data_(nullptr), length_(0), capacity_(0) {
    if (str) {
        length_ = std::strlen(str);
        capacity_ = length_ + 1;
        data_ = new char[capacity_];
        std::strcpy(data_, str);
    } else {
        data_ = new char[1];
        data_[0] = '\0';
    }
}

String::String(const String& other)
    : data_(nullptr), length_(other.length_), capacity_(other.capacity_) {
    data_ = new char[capacity_];
    std::strcpy(data_, other.data_);
}

String::String(String&& other) noexcept
    : data_(other.data_), length_(other.length_), capacity_(other.capacity_) {
    other.data_ = new char[1];
    other.data_[0] = '\0';
    other.length_ = 0;
    other.capacity_ = 1;
}

String::~String() {
    delete[] data_;
}

String& String::operator=(const String& other) {
    if (this != &other) {
        delete[] data_;
        length_ = other.length_;
        capacity_ = other.capacity_;
        data_ = new char[capacity_];
        std::strcpy(data_, other.data_);
    }
    return *this;
}

String& String::operator=(String&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        length_ = other.length_;
        capacity_ = other.capacity_;
        other.data_ = new char[1];
        other.data_[0] = '\0';
        other.length_ = 0;
        other.capacity_ = 1;
    }
    return *this;
}

String& String::operator=(const char* str) {
    delete[] data_;
    if (str) {
        length_ = std::strlen(str);
        capacity_ = length_ + 1;
        data_ = new char[capacity_];
        std::strcpy(data_, str);
    } else {
        data_ = new char[1];
        data_[0] = '\0';
        length_ = 0;
        capacity_ = 1;
    }
    return *this;
}

char& String::operator[](size_t index) {
    return data_[index];
}

const char& String::operator[](size_t index) const {
    return data_[index];
}

void String::grow(size_t newCapacity) {
    if (newCapacity > capacity_) {
        char* newData = new char[newCapacity];
        std::strcpy(newData, data_);
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }
}

String String::operator+(const String& other) const {
    String result;
    result.length_ = length_ + other.length_;
    result.capacity_ = result.length_ + 1;
    delete[] result.data_;
    result.data_ = new char[result.capacity_];
    std::strcpy(result.data_, data_);
    std::strcat(result.data_, other.data_);
    return result;
}

String String::operator+(const char* str) const {
    return *this + String(str);
}

String& String::operator+=(const String& other) {
    size_t newLength = length_ + other.length_;
    grow(newLength + 1);
    std::strcat(data_, other.data_);
    length_ = newLength;
    return *this;
}

String& String::operator+=(const char* str) {
    if (str) {
        size_t strLen = std::strlen(str);
        size_t newLength = length_ + strLen;
        grow(newLength + 1);
        std::strcat(data_, str);
        length_ = newLength;
    }
    return *this;
}

String& String::operator+=(char c) {
    grow(length_ + 2);
    data_[length_] = c;
    data_[length_ + 1] = '\0';
    ++length_;
    return *this;
}

bool String::operator==(const String& other) const {
    return std::strcmp(data_, other.data_) == 0;
}

bool String::operator!=(const String& other) const {
    return !(*this == other);
}

bool String::operator<(const String& other) const {
    return std::strcmp(data_, other.data_) < 0;
}

bool String::operator>(const String& other) const {
    return other < *this;
}

bool String::operator<=(const String& other) const {
    return !(other < *this);
}

bool String::operator>=(const String& other) const {
    return !(*this < other);
}

String operator+(const char* lhs, const String& rhs) {
    return String(lhs) + rhs;
}

std::ostream& operator<<(std::ostream& os, const String& s) {
    return os << s.data_;
}

std::istream& operator>>(std::istream& is, String& s) {
    char buffer[1024];
    is >> buffer;
    s = buffer;
    return is;
}

}  // namespace ops
