/**
 * string_utils.h - StringUtils class for string manipulation
 */

#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>

namespace strutil {

/**
 * StringUtils - A utility class for string manipulation.
 *
 * Provides common string operations like case conversion,
 * trimming, splitting, and searching.
 */
class StringUtils {
public:
    StringUtils() = default;
    ~StringUtils() = default;

    // Case conversion
    std::string toUpper(const std::string& str) const;
    std::string toLower(const std::string& str) const;
    std::string capitalize(const std::string& str) const;
    std::string titleCase(const std::string& str) const;

    // Whitespace handling
    std::string trim(const std::string& str) const;
    std::string trimLeft(const std::string& str) const;
    std::string trimRight(const std::string& str) const;

    // String operations
    std::string reverse(const std::string& str) const;
    std::string repeat(const std::string& str, int times) const;
    std::string padLeft(const std::string& str, size_t width, char fill = ' ') const;
    std::string padRight(const std::string& str, size_t width, char fill = ' ') const;

    // Predicates
    bool startsWith(const std::string& str, const std::string& prefix) const;
    bool endsWith(const std::string& str, const std::string& suffix) const;
    bool contains(const std::string& str, const std::string& substr) const;
    bool isPalindrome(const std::string& str) const;
    bool isBlank(const std::string& str) const;

    // Replace and split
    std::string replaceAll(const std::string& str, const std::string& from, const std::string& to) const;
    std::string replaceFirst(const std::string& str, const std::string& from, const std::string& to) const;
    std::vector<std::string> split(const std::string& str, char delimiter) const;
    std::vector<std::string> split(const std::string& str, const std::string& delimiter) const;
    std::string join(const std::vector<std::string>& parts, const std::string& delimiter) const;

    // Statistics
    int countWords(const std::string& str) const;
    int countChar(const std::string& str, char c) const;
    int countSubstring(const std::string& str, const std::string& substr) const;
};

/**
 * StringBuilder - A mutable string builder class.
 *
 * Efficiently builds strings through chained operations.
 */
class StringBuilder {
public:
    StringBuilder() = default;
    explicit StringBuilder(const std::string& initial);
    ~StringBuilder() = default;

    StringBuilder& append(const std::string& str);
    StringBuilder& append(char c);
    StringBuilder& append(int value);
    StringBuilder& appendLine(const std::string& str = "");

    StringBuilder& insert(size_t pos, const std::string& str);
    StringBuilder& remove(size_t pos, size_t len);
    StringBuilder& replace(size_t pos, size_t len, const std::string& str);

    StringBuilder& reverse();
    StringBuilder& clear();

    std::string toString() const;
    size_t length() const;
    bool isEmpty() const;

    char charAt(size_t index) const;
    StringBuilder& setCharAt(size_t index, char c);

private:
    std::string buffer_;
};

}  // namespace strutil

#endif  // STRING_UTILS_H
