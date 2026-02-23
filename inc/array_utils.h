/**
 * array_utils.h - Array utility classes
 */

#ifndef ARRAY_UTILS_H
#define ARRAY_UTILS_H

#include <vector>
#include <functional>
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <cmath>

namespace array {

/**
 * ArrayStats - Statistical operations on numeric arrays.
 *
 * Template class for computing statistics on arrays of numeric types.
 */
template<typename T>
class ArrayStats {
public:
    explicit ArrayStats(const std::vector<T>& data) : data_(data) {}

    T findMax() const;
    T findMin() const;
    T sum() const;
    double average() const;
    double variance() const;
    double standardDeviation() const;
    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    const std::vector<T>& data() const { return data_; }

private:
    std::vector<T> data_;
};

/**
 * ArrayOperations - Common array manipulation operations.
 *
 * Provides sorting, searching, and filtering operations.
 */
class ArrayOperations {
public:
    ArrayOperations() = default;
    ~ArrayOperations() = default;

    // Sorting
    std::vector<int> sortAscending(std::vector<int> arr) const;
    std::vector<int> sortDescending(std::vector<int> arr) const;
    std::vector<int> removeDuplicates(std::vector<int> arr) const;

    // Searching
    int binarySearch(const std::vector<int>& arr, int target) const;
    int linearSearch(const std::vector<int>& arr, int target) const;
    std::vector<int> findAll(const std::vector<int>& arr, int target) const;

    // Merge
    std::vector<int> mergeSorted(const std::vector<int>& a, const std::vector<int>& b) const;

    // Predicates
    bool isSorted(const std::vector<int>& arr) const;
    int countOccurrences(const std::vector<int>& arr, int value) const;
};

/**
 * ArrayFilter - Filtering operations on arrays.
 *
 * Provides various filtering methods using predicates.
 */
class ArrayFilter {
public:
    ArrayFilter() = default;
    ~ArrayFilter() = default;

    std::vector<int> filterPositive(const std::vector<int>& arr) const;
    std::vector<int> filterNegative(const std::vector<int>& arr) const;
    std::vector<int> filterEven(const std::vector<int>& arr) const;
    std::vector<int> filterOdd(const std::vector<int>& arr) const;
    std::vector<int> filterBy(const std::vector<int>& arr, std::function<bool(int)> predicate) const;
    std::vector<int> filterInRange(const std::vector<int>& arr, int min, int max) const;
    std::vector<int> getPrimesInRange(const std::vector<int>& arr) const;
};

/**
 * IntArray - A wrapper class for integer arrays with convenience methods.
 *
 * Combines stats, operations, and filtering in one class.
 */
class IntArray {
public:
    IntArray() = default;
    explicit IntArray(const std::vector<int>& data);
    IntArray(std::initializer_list<int> init);
    ~IntArray() = default;

    // Element access
    int& operator[](size_t index);
    const int& operator[](size_t index) const;
    int at(size_t index) const;

    // Capacity
    size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }
    void reserve(size_t capacity) { data_.reserve(capacity); }

    // Modifiers
    void push_back(int value);
    void pop_back();
    void clear();
    void insert(size_t index, int value);
    void erase(size_t index);

    // Statistics
    int max() const;
    int min() const;
    int sum() const;
    double average() const;

    // Operations
    IntArray sorted() const;
    IntArray reversed() const;
    IntArray unique() const;

    // Searching
    int find(int value) const;
    bool contains(int value) const;
    int count(int value) const;

    // Raw access
    const std::vector<int>& toVector() const { return data_; }
    std::vector<int>& toVector() { return data_; }

private:
    std::vector<int> data_;
};

// ============== Template implementations ==============

template<typename T>
T ArrayStats<T>::findMax() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    return *std::max_element(data_.begin(), data_.end());
}

template<typename T>
T ArrayStats<T>::findMin() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    return *std::min_element(data_.begin(), data_.end());
}

template<typename T>
T ArrayStats<T>::sum() const {
    return std::accumulate(data_.begin(), data_.end(), T{});
}

template<typename T>
double ArrayStats<T>::average() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    return static_cast<double>(sum()) / data_.size();
}

template<typename T>
double ArrayStats<T>::variance() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    double avg = average();
    double sumSq = 0;
    for (const T& x : data_) {
        double diff = static_cast<double>(x) - avg;
        sumSq += diff * diff;
    }
    return sumSq / data_.size();
}

template<typename T>
double ArrayStats<T>::standardDeviation() const {
    return std::sqrt(variance());
}

}  // namespace array

#endif  // ARRAY_UTILS_H
