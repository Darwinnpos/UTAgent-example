/**
 * modern_cpp.cpp - C++11/14/17 现代特性实现
 */

#include "modern_cpp.h"
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <sstream>

namespace modern {

// ============== enum class 工具函数 ==============

std::string colorToString(Color c) {
    switch (c) {
        case Color::Red:    return "Red";
        case Color::Green:  return "Green";
        case Color::Blue:   return "Blue";
        case Color::Yellow: return "Yellow";
        default:            return "Unknown";
    }
}

Color stringToColor(const std::string& s) {
    if (s == "Red")    return Color::Red;
    if (s == "Green")  return Color::Green;
    if (s == "Blue")   return Color::Blue;
    if (s == "Yellow") return Color::Yellow;
    throw std::invalid_argument("Unknown color: " + s);
}

bool hasPermission(Permission perms, Permission check) {
    return (static_cast<unsigned int>(perms) & static_cast<unsigned int>(check)) != 0;
}

Permission operator|(Permission a, Permission b) {
    return static_cast<Permission>(
        static_cast<unsigned int>(a) | static_cast<unsigned int>(b));
}

Permission operator&(Permission a, Permission b) {
    return static_cast<Permission>(
        static_cast<unsigned int>(a) & static_cast<unsigned int>(b));
}

// ============== Buffer (Rule of 5) ==============

int Buffer::instanceCount_ = 0;
int Buffer::copyCount_ = 0;
int Buffer::moveCount_ = 0;

Buffer::Buffer() : data_(nullptr), size_(0), capacity_(0) {
    ++instanceCount_;
}

Buffer::Buffer(size_t size) : data_(nullptr), size_(size), capacity_(size) {
    if (size > 0) {
        data_ = new char[size];
        std::memset(data_, 0, size);
    }
    ++instanceCount_;
}

Buffer::Buffer(const Buffer& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (other.data_ && other.capacity_ > 0) {
        data_ = new char[other.capacity_];
        std::memcpy(data_, other.data_, other.size_);
    }
    ++instanceCount_;
    ++copyCount_;
}

Buffer::Buffer(Buffer&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    ++instanceCount_;
    ++moveCount_;
}

Buffer& Buffer::operator=(const Buffer& other) {
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        if (other.data_ && other.capacity_ > 0) {
            data_ = new char[other.capacity_];
            std::memcpy(data_, other.data_, other.size_);
        } else {
            data_ = nullptr;
        }
        ++copyCount_;
    }
    return *this;
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        ++moveCount_;
    }
    return *this;
}

Buffer::~Buffer() {
    delete[] data_;
    --instanceCount_;
}

char& Buffer::operator[](size_t index) {
    return data_[index];
}

const char& Buffer::operator[](size_t index) const {
    return data_[index];
}

char& Buffer::at(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Buffer index out of range");
    }
    return data_[index];
}

const char& Buffer::at(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Buffer index out of range");
    }
    return data_[index];
}

void Buffer::resize(size_t newSize) {
    if (newSize > capacity_) {
        char* newData = new char[newSize];
        if (data_) {
            std::memcpy(newData, data_, std::min(size_, newSize));
            delete[] data_;
        }
        if (newSize > size_) {
            std::memset(newData + size_, 0, newSize - size_);
        }
        data_ = newData;
        capacity_ = newSize;
    }
    size_ = newSize;
}

void Buffer::clear() noexcept {
    size_ = 0;
}

void Buffer::fill(char value) noexcept {
    if (data_ && size_ > 0) {
        std::memset(data_, value, size_);
    }
}

void Buffer::swap(Buffer& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Buffer::resetCounters() noexcept {
    copyCount_ = 0;
    moveCount_ = 0;
}

// ============== Counter (静态成员) ==============

int Counter::totalInstances_ = 0;
int Counter::totalIncrements_ = 0;

Counter::Counter() : value_(0), name_("unnamed") {
    ++totalInstances_;
}

Counter::Counter(const std::string& name) : value_(0), name_(name) {
    ++totalInstances_;
}

Counter::~Counter() {
    --totalInstances_;
}

void Counter::increment() {
    if (value_ < MAX_VALUE) {
        ++value_;
        ++totalIncrements_;
    }
}

void Counter::decrement() {
    if (value_ > 0) {
        --value_;
    }
}

void Counter::resetGlobalStats() {
    totalIncrements_ = 0;
}

Counter Counter::createNamed(const std::string& prefix, int id) {
    return Counter(prefix + "_" + std::to_string(id));
}

std::unique_ptr<Counter> Counter::createUnique(const std::string& name) {
    return std::make_unique<Counter>(name);
}

// ============== OptionalDemo ==============

std::optional<int> OptionalDemo::parseInt(const std::string& s) {
    if (s.empty()) {
        return std::nullopt;
    }
    try {
        size_t pos;
        int result = std::stoi(s, &pos);
        if (pos != s.length()) {
            return std::nullopt;
        }
        return result;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<double> OptionalDemo::parseDouble(const std::string& s) {
    if (s.empty()) {
        return std::nullopt;
    }
    try {
        size_t pos;
        double result = std::stod(s, &pos);
        if (pos != s.length()) {
            return std::nullopt;
        }
        return result;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<std::string> OptionalDemo::getEnvVar(const std::string& name) {
    const char* value = std::getenv(name.c_str());
    if (value) {
        return std::string(value);
    }
    return std::nullopt;
}

void OptionalDemo::setConfig(const std::string& key, std::optional<std::string> value) {
    for (auto& pair : config_) {
        if (pair.first == key) {
            pair.second = value;
            return;
        }
    }
    config_.emplace_back(key, value);
}

std::optional<std::string> OptionalDemo::getConfig(const std::string& key) const {
    for (const auto& pair : config_) {
        if (pair.first == key) {
            return pair.second;
        }
    }
    return std::nullopt;
}

// ============== TypeDeduction ==============

auto TypeDeduction::getValues() const -> const std::vector<int>& {
    return values_;
}

auto TypeDeduction::getValuesCopy() const -> std::vector<int> {
    return values_;
}

// ============== 结构化绑定支持 ==============

Result computeResult(int input) {
    if (input < 0) {
        return {false, 0, "Negative input not allowed"};
    }
    if (input > 100) {
        return {false, 0, "Input exceeds maximum"};
    }
    return {true, input * 2, "Success"};
}

MinMax findMinMax(const std::vector<int>& values) {
    if (values.empty()) {
        return {0, 0};
    }
    auto [minIt, maxIt] = std::minmax_element(values.begin(), values.end());
    return {*minIt, *maxIt};
}

std::pair<bool, std::string> validateInput(const std::string& input) {
    if (input.empty()) {
        return {false, "Input is empty"};
    }
    if (input.length() > 100) {
        return {false, "Input too long"};
    }
    return {true, "Valid"};
}

std::tuple<int, double, std::string> getMultipleValues() {
    return std::make_tuple(42, 3.14, "hello");
}

// ============== Singleton ==============

Singleton& Singleton::getInstance() {
    static Singleton instance;
    return instance;
}

// ============== Derived 类 ==============

void Derived::process() {
    // 实现
}

int Derived::calculate(int x) {
    return x * 2;
}

void FinalClass::process() {
    // 实现
}

// ============== DelegatingCtor ==============

DelegatingCtor::DelegatingCtor(int value, const std::string& name)
    : value_(value), name_(name) {}

}  // namespace modern
