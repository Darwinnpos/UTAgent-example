/**
 * string_utils.cpp - StringUtils and StringBuilder class implementations
 */

#include "string_utils.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>

namespace strutil {

// ============== StringUtils ==============

std::string StringUtils::toUpper(const std::string& str) const {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string StringUtils::toLower(const std::string& str) const {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

std::string StringUtils::capitalize(const std::string& str) const {
    if (str.empty()) return str;
    std::string result = toLower(str);
    result[0] = std::toupper(result[0]);
    return result;
}

std::string StringUtils::titleCase(const std::string& str) const {
    std::string result = str;
    bool newWord = true;

    for (size_t i = 0; i < result.length(); i++) {
        if (std::isspace(result[i])) {
            newWord = true;
        } else if (newWord) {
            result[i] = std::toupper(result[i]);
            newWord = false;
        } else {
            result[i] = std::tolower(result[i]);
        }
    }
    return result;
}

std::string StringUtils::trim(const std::string& str) const {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::string StringUtils::trimLeft(const std::string& str) const {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    return str.substr(start);
}

std::string StringUtils::trimRight(const std::string& str) const {
    size_t end = str.find_last_not_of(" \t\n\r");
    if (end == std::string::npos) {
        return "";
    }
    return str.substr(0, end + 1);
}

std::string StringUtils::reverse(const std::string& str) const {
    std::string result = str;
    std::reverse(result.begin(), result.end());
    return result;
}

std::string StringUtils::repeat(const std::string& str, int times) const {
    if (times <= 0) return "";
    std::string result;
    result.reserve(str.length() * times);
    for (int i = 0; i < times; i++) {
        result += str;
    }
    return result;
}

std::string StringUtils::padLeft(const std::string& str, size_t width, char fill) const {
    if (str.length() >= width) {
        return str;
    }
    return std::string(width - str.length(), fill) + str;
}

std::string StringUtils::padRight(const std::string& str, size_t width, char fill) const {
    if (str.length() >= width) {
        return str;
    }
    return str + std::string(width - str.length(), fill);
}

bool StringUtils::startsWith(const std::string& str, const std::string& prefix) const {
    if (prefix.length() > str.length()) {
        return false;
    }
    return str.compare(0, prefix.length(), prefix) == 0;
}

bool StringUtils::endsWith(const std::string& str, const std::string& suffix) const {
    if (suffix.length() > str.length()) {
        return false;
    }
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}

bool StringUtils::contains(const std::string& str, const std::string& substr) const {
    return str.find(substr) != std::string::npos;
}

bool StringUtils::isPalindrome(const std::string& str) const {
    std::string clean;
    for (char c : str) {
        if (std::isalnum(c)) {
            clean += std::tolower(c);
        }
    }
    std::string reversed = clean;
    std::reverse(reversed.begin(), reversed.end());
    return clean == reversed;
}

bool StringUtils::isBlank(const std::string& str) const {
    return trim(str).empty();
}

std::string StringUtils::replaceAll(const std::string& str, const std::string& from, const std::string& to) const {
    if (from.empty()) {
        return str;
    }
    std::string result = str;
    size_t pos = 0;
    while ((pos = result.find(from, pos)) != std::string::npos) {
        result.replace(pos, from.length(), to);
        pos += to.length();
    }
    return result;
}

std::string StringUtils::replaceFirst(const std::string& str, const std::string& from, const std::string& to) const {
    if (from.empty()) {
        return str;
    }
    std::string result = str;
    size_t pos = result.find(from);
    if (pos != std::string::npos) {
        result.replace(pos, from.length(), to);
    }
    return result;
}

std::vector<std::string> StringUtils::split(const std::string& str, char delimiter) const {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

std::vector<std::string> StringUtils::split(const std::string& str, const std::string& delimiter) const {
    std::vector<std::string> tokens;
    if (delimiter.empty()) {
        tokens.push_back(str);
        return tokens;
    }

    size_t start = 0;
    size_t end = str.find(delimiter);

    while (end != std::string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + delimiter.length();
        end = str.find(delimiter, start);
    }
    tokens.push_back(str.substr(start));

    return tokens;
}

std::string StringUtils::join(const std::vector<std::string>& parts, const std::string& delimiter) const {
    if (parts.empty()) {
        return "";
    }
    std::string result = parts[0];
    for (size_t i = 1; i < parts.size(); i++) {
        result += delimiter + parts[i];
    }
    return result;
}

int StringUtils::countWords(const std::string& str) const {
    std::istringstream iss(str);
    int count = 0;
    std::string word;
    while (iss >> word) {
        count++;
    }
    return count;
}

int StringUtils::countChar(const std::string& str, char c) const {
    return std::count(str.begin(), str.end(), c);
}

int StringUtils::countSubstring(const std::string& str, const std::string& substr) const {
    if (substr.empty()) return 0;

    int count = 0;
    size_t pos = 0;
    while ((pos = str.find(substr, pos)) != std::string::npos) {
        count++;
        pos += substr.length();
    }
    return count;
}

// ============== StringBuilder ==============

StringBuilder::StringBuilder(const std::string& initial) : buffer_(initial) {}

StringBuilder& StringBuilder::append(const std::string& str) {
    buffer_ += str;
    return *this;
}

StringBuilder& StringBuilder::append(char c) {
    buffer_ += c;
    return *this;
}

StringBuilder& StringBuilder::append(int value) {
    buffer_ += std::to_string(value);
    return *this;
}

StringBuilder& StringBuilder::appendLine(const std::string& str) {
    buffer_ += str + "\n";
    return *this;
}

StringBuilder& StringBuilder::insert(size_t pos, const std::string& str) {
    if (pos > buffer_.length()) {
        throw std::out_of_range("Insert position out of range");
    }
    buffer_.insert(pos, str);
    return *this;
}

StringBuilder& StringBuilder::remove(size_t pos, size_t len) {
    if (pos >= buffer_.length()) {
        throw std::out_of_range("Remove position out of range");
    }
    buffer_.erase(pos, len);
    return *this;
}

StringBuilder& StringBuilder::replace(size_t pos, size_t len, const std::string& str) {
    if (pos >= buffer_.length()) {
        throw std::out_of_range("Replace position out of range");
    }
    buffer_.replace(pos, len, str);
    return *this;
}

StringBuilder& StringBuilder::reverse() {
    std::reverse(buffer_.begin(), buffer_.end());
    return *this;
}

StringBuilder& StringBuilder::clear() {
    buffer_.clear();
    return *this;
}

std::string StringBuilder::toString() const {
    return buffer_;
}

size_t StringBuilder::length() const {
    return buffer_.length();
}

bool StringBuilder::isEmpty() const {
    return buffer_.empty();
}

char StringBuilder::charAt(size_t index) const {
    if (index >= buffer_.length()) {
        throw std::out_of_range("Index out of range");
    }
    return buffer_[index];
}

StringBuilder& StringBuilder::setCharAt(size_t index, char c) {
    if (index >= buffer_.length()) {
        throw std::out_of_range("Index out of range");
    }
    buffer_[index] = c;
    return *this;
}

}  // namespace strutil
