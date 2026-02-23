/**
 * array_utils.cpp - Array utility class implementations
 */

#include "array_utils.h"
#include "calculator.h"
#include <algorithm>
#include <set>

namespace array {

// ============== ArrayOperations ==============

std::vector<int> ArrayOperations::sortAscending(std::vector<int> arr) const {
    std::sort(arr.begin(), arr.end());
    return arr;
}

std::vector<int> ArrayOperations::sortDescending(std::vector<int> arr) const {
    std::sort(arr.begin(), arr.end(), std::greater<int>());
    return arr;
}

std::vector<int> ArrayOperations::removeDuplicates(std::vector<int> arr) const {
    std::sort(arr.begin(), arr.end());
    arr.erase(std::unique(arr.begin(), arr.end()), arr.end());
    return arr;
}

int ArrayOperations::binarySearch(const std::vector<int>& arr, int target) const {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            return mid;
        }
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int ArrayOperations::linearSearch(const std::vector<int>& arr, int target) const {
    for (size_t i = 0; i < arr.size(); i++) {
        if (arr[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::vector<int> ArrayOperations::findAll(const std::vector<int>& arr, int target) const {
    std::vector<int> indices;
    for (size_t i = 0; i < arr.size(); i++) {
        if (arr[i] == target) {
            indices.push_back(static_cast<int>(i));
        }
    }
    return indices;
}

std::vector<int> ArrayOperations::mergeSorted(const std::vector<int>& a, const std::vector<int>& b) const {
    std::vector<int> result;
    result.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) {
            result.push_back(a[i++]);
        } else {
            result.push_back(b[j++]);
        }
    }
    while (i < a.size()) result.push_back(a[i++]);
    while (j < b.size()) result.push_back(b[j++]);
    return result;
}

bool ArrayOperations::isSorted(const std::vector<int>& arr) const {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

int ArrayOperations::countOccurrences(const std::vector<int>& arr, int value) const {
    return static_cast<int>(std::count(arr.begin(), arr.end(), value));
}

// ============== ArrayFilter ==============

std::vector<int> ArrayFilter::filterPositive(const std::vector<int>& arr) const {
    std::vector<int> result;
    for (int x : arr) {
        if (x > 0) {
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> ArrayFilter::filterNegative(const std::vector<int>& arr) const {
    std::vector<int> result;
    for (int x : arr) {
        if (x < 0) {
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> ArrayFilter::filterEven(const std::vector<int>& arr) const {
    std::vector<int> result;
    for (int x : arr) {
        if (x % 2 == 0) {
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> ArrayFilter::filterOdd(const std::vector<int>& arr) const {
    std::vector<int> result;
    for (int x : arr) {
        if (x % 2 != 0) {
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> ArrayFilter::filterBy(const std::vector<int>& arr, std::function<bool(int)> predicate) const {
    std::vector<int> result;
    for (int x : arr) {
        if (predicate(x)) {
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> ArrayFilter::filterInRange(const std::vector<int>& arr, int min, int max) const {
    std::vector<int> result;
    for (int x : arr) {
        if (x >= min && x <= max) {
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> ArrayFilter::getPrimesInRange(const std::vector<int>& arr) const {
    std::vector<int> primes;
    for (int x : arr) {
        if (x > 0 && math::is_prime(x)) {
            primes.push_back(x);
        }
    }
    return primes;
}

// ============== IntArray ==============

IntArray::IntArray(const std::vector<int>& data) : data_(data) {}

IntArray::IntArray(std::initializer_list<int> init) : data_(init) {}

int& IntArray::operator[](size_t index) {
    return data_[index];
}

const int& IntArray::operator[](size_t index) const {
    return data_[index];
}

int IntArray::at(size_t index) const {
    if (index >= data_.size()) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

void IntArray::push_back(int value) {
    data_.push_back(value);
}

void IntArray::pop_back() {
    if (!data_.empty()) {
        data_.pop_back();
    }
}

void IntArray::clear() {
    data_.clear();
}

void IntArray::insert(size_t index, int value) {
    if (index > data_.size()) {
        throw std::out_of_range("Insert index out of range");
    }
    data_.insert(data_.begin() + index, value);
}

void IntArray::erase(size_t index) {
    if (index >= data_.size()) {
        throw std::out_of_range("Erase index out of range");
    }
    data_.erase(data_.begin() + index);
}

int IntArray::max() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    return *std::max_element(data_.begin(), data_.end());
}

int IntArray::min() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    return *std::min_element(data_.begin(), data_.end());
}

int IntArray::sum() const {
    return std::accumulate(data_.begin(), data_.end(), 0);
}

double IntArray::average() const {
    if (data_.empty()) {
        throw std::invalid_argument("Array is empty");
    }
    return static_cast<double>(sum()) / data_.size();
}

IntArray IntArray::sorted() const {
    std::vector<int> result = data_;
    std::sort(result.begin(), result.end());
    return IntArray(result);
}

IntArray IntArray::reversed() const {
    std::vector<int> result = data_;
    std::reverse(result.begin(), result.end());
    return IntArray(result);
}

IntArray IntArray::unique() const {
    std::vector<int> result = data_;
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    return IntArray(result);
}

int IntArray::find(int value) const {
    auto it = std::find(data_.begin(), data_.end(), value);
    if (it == data_.end()) {
        return -1;
    }
    return static_cast<int>(std::distance(data_.begin(), it));
}

bool IntArray::contains(int value) const {
    return find(value) != -1;
}

int IntArray::count(int value) const {
    return static_cast<int>(std::count(data_.begin(), data_.end(), value));
}

}  // namespace array
