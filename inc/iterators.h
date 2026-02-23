/**
 * iterators.h - 迭代器和容器测试场景
 *
 * 覆盖场景：
 * - 自定义迭代器 (前向、双向、随机访问)
 * - begin() / end() 接口
 * - const 迭代器
 * - 反向迭代器
 * - 范围 for 循环支持
 * - std::map / std::unordered_map 使用
 * - 迭代器适配器
 */

#ifndef ITERATORS_H
#define ITERATORS_H

#include <iterator>
#include <vector>
#include <map>
#include <unordered_map>
#include <list>
#include <string>
#include <memory>
#include <stdexcept>
#include <functional>

namespace iter {

// ============== 1. 简单容器 + 前向迭代器 ==============

template<typename T>
class SimpleList {
public:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

    // 前向迭代器
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(Node* node = nullptr) : current_(node) {}

        reference operator*() { return current_->data; }
        pointer operator->() { return &current_->data; }

        Iterator& operator++() {
            current_ = current_->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }

        // 允许 ConstIterator 访问 current_
        Node* node() const { return current_; }

    private:
        Node* current_;
    };

    // const 迭代器
    class ConstIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        ConstIterator(const Node* node = nullptr) : current_(node) {}
        ConstIterator(const Iterator& it) : current_(it.node()) {}

        reference operator*() const { return current_->data; }
        pointer operator->() const { return &current_->data; }

        ConstIterator& operator++() {
            current_ = current_->next;
            return *this;
        }

        ConstIterator operator++(int) {
            ConstIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const ConstIterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const ConstIterator& other) const {
            return !(*this == other);
        }

    private:
        const Node* current_;
    };

    // 类型别名
    using iterator = Iterator;
    using const_iterator = ConstIterator;

    SimpleList() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~SimpleList() {
        clear();
    }

    // 禁用拷贝 (简化实现)
    SimpleList(const SimpleList&) = delete;
    SimpleList& operator=(const SimpleList&) = delete;

    // 移动
    SimpleList(SimpleList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    // 修改操作
    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (!head_) {
            head_ = tail_ = newNode;
        } else {
            tail_->next = newNode;
            tail_ = newNode;
        }
        ++size_;
    }

    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head_;
        head_ = newNode;
        if (!tail_) {
            tail_ = newNode;
        }
        ++size_;
    }

    void clear() {
        while (head_) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    // 容量
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // 访问
    T& front() {
        if (!head_) throw std::out_of_range("List is empty");
        return head_->data;
    }

    const T& front() const {
        if (!head_) throw std::out_of_range("List is empty");
        return head_->data;
    }

    // 迭代器
    iterator begin() { return Iterator(head_); }
    iterator end() { return Iterator(nullptr); }
    const_iterator begin() const { return ConstIterator(head_); }
    const_iterator end() const { return ConstIterator(nullptr); }
    const_iterator cbegin() const { return ConstIterator(head_); }
    const_iterator cend() const { return ConstIterator(nullptr); }

private:
    Node* head_;
    Node* tail_;
    size_t size_;
};

// ============== 2. 动态数组 + 随机访问迭代器 ==============

template<typename T>
class DynamicArray {
public:
    // 随机访问迭代器
    class Iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(pointer ptr = nullptr) : ptr_(ptr) {}

        reference operator*() { return *ptr_; }
        pointer operator->() { return ptr_; }
        reference operator[](difference_type n) { return ptr_[n]; }

        Iterator& operator++() { ++ptr_; return *this; }
        Iterator operator++(int) { Iterator tmp = *this; ++ptr_; return tmp; }
        Iterator& operator--() { --ptr_; return *this; }
        Iterator operator--(int) { Iterator tmp = *this; --ptr_; return tmp; }

        Iterator& operator+=(difference_type n) { ptr_ += n; return *this; }
        Iterator& operator-=(difference_type n) { ptr_ -= n; return *this; }

        Iterator operator+(difference_type n) const { return Iterator(ptr_ + n); }
        Iterator operator-(difference_type n) const { return Iterator(ptr_ - n); }
        difference_type operator-(const Iterator& other) const { return ptr_ - other.ptr_; }

        bool operator==(const Iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const Iterator& other) const { return ptr_ != other.ptr_; }
        bool operator<(const Iterator& other) const { return ptr_ < other.ptr_; }
        bool operator>(const Iterator& other) const { return ptr_ > other.ptr_; }
        bool operator<=(const Iterator& other) const { return ptr_ <= other.ptr_; }
        bool operator>=(const Iterator& other) const { return ptr_ >= other.ptr_; }

        friend Iterator operator+(difference_type n, const Iterator& it) {
            return Iterator(it.ptr_ + n);
        }

        // 允许 ConstIterator 访问内部指针
        pointer get() const { return ptr_; }

    private:
        pointer ptr_;
    };

    // const 迭代器
    class ConstIterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        ConstIterator(pointer ptr = nullptr) : ptr_(ptr) {}
        ConstIterator(const Iterator& it) : ptr_(it.get()) {}

        reference operator*() const { return *ptr_; }
        pointer operator->() const { return ptr_; }
        reference operator[](difference_type n) const { return ptr_[n]; }

        ConstIterator& operator++() { ++ptr_; return *this; }
        ConstIterator operator++(int) { ConstIterator tmp = *this; ++ptr_; return tmp; }
        ConstIterator& operator--() { --ptr_; return *this; }
        ConstIterator operator--(int) { ConstIterator tmp = *this; --ptr_; return tmp; }

        ConstIterator& operator+=(difference_type n) { ptr_ += n; return *this; }
        ConstIterator& operator-=(difference_type n) { ptr_ -= n; return *this; }

        ConstIterator operator+(difference_type n) const { return ConstIterator(ptr_ + n); }
        ConstIterator operator-(difference_type n) const { return ConstIterator(ptr_ - n); }
        difference_type operator-(const ConstIterator& other) const { return ptr_ - other.ptr_; }

        bool operator==(const ConstIterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const ConstIterator& other) const { return ptr_ != other.ptr_; }
        bool operator<(const ConstIterator& other) const { return ptr_ < other.ptr_; }
        bool operator>(const ConstIterator& other) const { return ptr_ > other.ptr_; }
        bool operator<=(const ConstIterator& other) const { return ptr_ <= other.ptr_; }
        bool operator>=(const ConstIterator& other) const { return ptr_ >= other.ptr_; }

    private:
        pointer ptr_;
    };

    // 反向迭代器
    using reverse_iterator = std::reverse_iterator<Iterator>;
    using const_reverse_iterator = std::reverse_iterator<ConstIterator>;

    // 类型别名
    using iterator = Iterator;
    using const_iterator = ConstIterator;
    using value_type = T;
    using size_type = size_t;

    // 构造
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

    explicit DynamicArray(size_t n) : data_(nullptr), size_(n), capacity_(n) {
        if (n > 0) {
            data_ = new T[n]();
        }
    }

    DynamicArray(size_t n, const T& value) : data_(nullptr), size_(n), capacity_(n) {
        if (n > 0) {
            data_ = new T[n];
            std::fill(data_, data_ + n, value);
        }
    }

    DynamicArray(std::initializer_list<T> init)
        : data_(nullptr), size_(init.size()), capacity_(init.size()) {
        if (size_ > 0) {
            data_ = new T[size_];
            std::copy(init.begin(), init.end(), data_);
        }
    }

    // 拷贝
    DynamicArray(const DynamicArray& other)
        : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data_ = new T[capacity_];
            std::copy(other.data_, other.data_ + size_, data_);
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            data_ = capacity_ > 0 ? new T[capacity_] : nullptr;
            if (data_) {
                std::copy(other.data_, other.data_ + size_, data_);
            }
        }
        return *this;
    }

    // 移动
    DynamicArray(DynamicArray&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~DynamicArray() {
        delete[] data_;
    }

    // 元素访问
    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    T& at(size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }

    const T& at(size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }

    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }
    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }
    T* data() { return data_; }
    const T* data() const { return data_; }

    // 容量
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void reserve(size_t newCap) {
        if (newCap > capacity_) {
            T* newData = new T[newCap];
            if (data_) {
                std::move(data_, data_ + size_, newData);
                delete[] data_;
            }
            data_ = newData;
            capacity_ = newCap;
        }
    }

    // 修改
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_++] = value;
    }

    void push_back(T&& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_++] = std::move(value);
    }

    void pop_back() {
        if (size_ > 0) --size_;
    }

    void clear() { size_ = 0; }

    // 迭代器
    iterator begin() { return Iterator(data_); }
    iterator end() { return Iterator(data_ + size_); }
    const_iterator begin() const { return ConstIterator(data_); }
    const_iterator end() const { return ConstIterator(data_ + size_); }
    const_iterator cbegin() const { return ConstIterator(data_); }
    const_iterator cend() const { return ConstIterator(data_ + size_); }

    // 反向迭代器
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

private:
    T* data_;
    size_t size_;
    size_t capacity_;
};

// ============== 3. 键值对存储 (使用 std::map) ==============

template<typename K, typename V>
class Dictionary {
public:
    using MapType = std::map<K, V>;
    using iterator = typename MapType::iterator;
    using const_iterator = typename MapType::const_iterator;

    // 基本操作
    void set(const K& key, const V& value) {
        data_[key] = value;
    }

    V& get(const K& key) {
        auto it = data_.find(key);
        if (it == data_.end()) {
            throw std::out_of_range("Key not found");
        }
        return it->second;
    }

    const V& get(const K& key) const {
        auto it = data_.find(key);
        if (it == data_.end()) {
            throw std::out_of_range("Key not found");
        }
        return it->second;
    }

    V getOrDefault(const K& key, const V& defaultValue) const {
        auto it = data_.find(key);
        return (it != data_.end()) ? it->second : defaultValue;
    }

    bool contains(const K& key) const {
        return data_.find(key) != data_.end();
    }

    bool remove(const K& key) {
        return data_.erase(key) > 0;
    }

    void clear() {
        data_.clear();
    }

    // 容量
    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    // 迭代器
    iterator begin() { return data_.begin(); }
    iterator end() { return data_.end(); }
    const_iterator begin() const { return data_.begin(); }
    const_iterator end() const { return data_.end(); }
    const_iterator cbegin() const { return data_.cbegin(); }
    const_iterator cend() const { return data_.cend(); }

    // 键/值列表
    std::vector<K> keys() const {
        std::vector<K> result;
        result.reserve(data_.size());
        for (const auto& pair : data_) {
            result.push_back(pair.first);
        }
        return result;
    }

    std::vector<V> values() const {
        std::vector<V> result;
        result.reserve(data_.size());
        for (const auto& pair : data_) {
            result.push_back(pair.second);
        }
        return result;
    }

private:
    MapType data_;
};

// ============== 4. 哈希表封装 (使用 std::unordered_map) ==============

template<typename K, typename V>
class HashMap {
public:
    using MapType = std::unordered_map<K, V>;
    using iterator = typename MapType::iterator;
    using const_iterator = typename MapType::const_iterator;

    void put(const K& key, const V& value) {
        data_[key] = value;
    }

    V* find(const K& key) {
        auto it = data_.find(key);
        return (it != data_.end()) ? &it->second : nullptr;
    }

    const V* find(const K& key) const {
        auto it = data_.find(key);
        return (it != data_.end()) ? &it->second : nullptr;
    }

    bool containsKey(const K& key) const {
        return data_.find(key) != data_.end();
    }

    bool erase(const K& key) {
        return data_.erase(key) > 0;
    }

    void clear() { data_.clear(); }
    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    // 迭代器
    iterator begin() { return data_.begin(); }
    iterator end() { return data_.end(); }
    const_iterator begin() const { return data_.begin(); }
    const_iterator end() const { return data_.end(); }

    // 桶信息 (哈希表特有)
    size_t bucketCount() const { return data_.bucket_count(); }
    float loadFactor() const { return data_.load_factor(); }

private:
    MapType data_;
};

// ============== 5. 范围生成器 ==============

class Range {
public:
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = int;
        using difference_type = int;
        using pointer = int*;
        using reference = int;

        Iterator(int value, int step) : value_(value), step_(step) {}

        reference operator*() const { return value_; }

        Iterator& operator++() {
            value_ += step_;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return value_ == other.value_;
        }

        bool operator!=(const Iterator& other) const {
            // 特殊处理：step可能导致跳过end
            if (step_ > 0) {
                return value_ < other.value_;
            } else {
                return value_ > other.value_;
            }
        }

    private:
        int value_;
        int step_;
    };

    Range(int end) : start_(0), end_(end), step_(1) {}
    Range(int start, int end) : start_(start), end_(end), step_(1) {}
    Range(int start, int end, int step) : start_(start), end_(end), step_(step) {
        if (step == 0) throw std::invalid_argument("Step cannot be zero");
    }

    Iterator begin() const { return Iterator(start_, step_); }
    Iterator end() const { return Iterator(end_, step_); }

private:
    int start_;
    int end_;
    int step_;
};

// ============== 6. 过滤迭代器适配器 ==============

template<typename Iterator, typename Predicate>
class FilterIterator {
public:
    using value_type = typename std::iterator_traits<Iterator>::value_type;
    using reference = typename std::iterator_traits<Iterator>::reference;
    using pointer = typename std::iterator_traits<Iterator>::pointer;
    using iterator_category = std::forward_iterator_tag;
    using difference_type = typename std::iterator_traits<Iterator>::difference_type;

    FilterIterator(Iterator current, Iterator end, Predicate pred)
        : current_(current), end_(end), pred_(pred) {
        advanceToValid();
    }

    reference operator*() { return *current_; }
    pointer operator->() { return &(*current_); }

    FilterIterator& operator++() {
        ++current_;
        advanceToValid();
        return *this;
    }

    FilterIterator operator++(int) {
        FilterIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    bool operator==(const FilterIterator& other) const {
        return current_ == other.current_;
    }

    bool operator!=(const FilterIterator& other) const {
        return !(*this == other);
    }

private:
    void advanceToValid() {
        while (current_ != end_ && !pred_(*current_)) {
            ++current_;
        }
    }

    Iterator current_;
    Iterator end_;
    Predicate pred_;
};

// 辅助函数创建过滤视图
template<typename Container, typename Predicate>
class FilterView {
public:
    using Iterator = typename Container::iterator;
    using ConstIterator = typename Container::const_iterator;

    FilterView(Container& container, Predicate pred)
        : container_(container), pred_(pred) {}

    auto begin() {
        return FilterIterator<Iterator, Predicate>(
            container_.begin(), container_.end(), pred_);
    }

    auto end() {
        return FilterIterator<Iterator, Predicate>(
            container_.end(), container_.end(), pred_);
    }

private:
    Container& container_;
    Predicate pred_;
};

template<typename Container, typename Predicate>
FilterView<Container, Predicate> filter(Container& c, Predicate p) {
    return FilterView<Container, Predicate>(c, p);
}

}  // namespace iter

#endif  // ITERATORS_H
