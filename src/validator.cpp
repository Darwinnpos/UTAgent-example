/**
 * validator.cpp - Data validation utility class implementations
 */

#include "validator.h"
#include <regex>
#include <cctype>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <cmath>

namespace validate {

// ============== FormatValidator ==============

bool FormatValidator::isValidEmail(const std::string& email) const {
    if (email.empty() || email.length() > 254) {
        return false;
    }

    std::string trimmed = strUtils_.trim(email);
    if (trimmed != email) {
        return false;
    }

    size_t atPos = email.find('@');
    if (atPos == std::string::npos || atPos == 0) {
        return false;
    }

    if (email.find('@', atPos + 1) != std::string::npos) {
        return false;
    }

    std::string local = email.substr(0, atPos);
    std::string domain = email.substr(atPos + 1);

    if (local.empty() || local.length() > 64) {
        return false;
    }

    if (domain.empty() || domain.length() > 253) {
        return false;
    }

    size_t dotPos = domain.find('.');
    if (dotPos == std::string::npos || dotPos == 0) {
        return false;
    }
    if (domain[domain.length() - 1] == '.') {
        return false;
    }

    return true;
}

bool FormatValidator::isValidPhone(const std::string& phone) const {
    if (phone.empty()) {
        return false;
    }

    std::string trimmed = strUtils_.trim(phone);
    int digitCount = 0;

    for (char c : trimmed) {
        if (std::isdigit(c)) {
            digitCount++;
        } else if (c != '-' && c != ' ' && c != '(' && c != ')' && c != '+') {
            return false;
        }
    }

    return digitCount >= 10 && digitCount <= 15;
}

bool FormatValidator::isValidIP(const std::string& ip) const {
    std::string trimmed = strUtils_.trim(ip);

    int dots = 0;
    int num = 0;
    bool hasDigit = false;

    for (size_t i = 0; i <= trimmed.length(); i++) {
        if (i == trimmed.length() || trimmed[i] == '.') {
            if (!hasDigit || num > 255) {
                return false;
            }
            if (i < trimmed.length()) {
                dots++;
            }
            num = 0;
            hasDigit = false;
        } else if (std::isdigit(trimmed[i])) {
            if (!hasDigit && trimmed[i] == '0' && i + 1 < trimmed.length() && trimmed[i + 1] != '.') {
                return false;
            }
            num = num * 10 + (trimmed[i] - '0');
            hasDigit = true;
        } else {
            return false;
        }
    }

    return dots == 3;
}

bool FormatValidator::isValidIPv6(const std::string& ip) const {
    std::string trimmed = strUtils_.trim(ip);

    int colons = 0;
    bool hasDoubleColon = false;

    for (size_t i = 0; i < trimmed.length(); i++) {
        char c = trimmed[i];
        if (c == ':') {
            colons++;
            if (i + 1 < trimmed.length() && trimmed[i + 1] == ':') {
                if (hasDoubleColon) return false;
                hasDoubleColon = true;
            }
        } else if (!std::isxdigit(c)) {
            return false;
        }
    }

    if (hasDoubleColon) {
        return colons >= 2 && colons <= 7;
    }
    return colons == 7;
}

bool FormatValidator::isValidURL(const std::string& url) const {
    if (url.empty()) return false;

    std::string trimmed = strUtils_.trim(url);

    if (!strUtils_.startsWith(trimmed, "http://") &&
        !strUtils_.startsWith(trimmed, "https://") &&
        !strUtils_.startsWith(trimmed, "ftp://")) {
        return false;
    }

    size_t protocolEnd = trimmed.find("://") + 3;
    if (protocolEnd >= trimmed.length()) {
        return false;
    }

    std::string rest = trimmed.substr(protocolEnd);
    if (rest.empty() || rest[0] == '/') {
        return false;
    }

    return true;
}

// ============== DateTimeValidator ==============

bool DateTimeValidator::isLeapYear(int year) const {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int DateTimeValidator::daysInMonth(int year, int month) const {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

bool DateTimeValidator::isValidDate(int year, int month, int day) const {
    if (month < 1 || month > 12) {
        return false;
    }
    if (day < 1) {
        return false;
    }
    return day <= daysInMonth(year, month);
}

bool DateTimeValidator::isValidTime(int hour, int minute, int second) const {
    return hour >= 0 && hour < 24 &&
           minute >= 0 && minute < 60 &&
           second >= 0 && second < 60;
}

// ============== CreditCardValidator ==============

std::string CreditCardValidator::cleanCardNumber(const std::string& cardNumber) const {
    std::string cleaned;
    for (char c : cardNumber) {
        if (std::isdigit(c)) {
            cleaned += c;
        }
    }
    return cleaned;
}

bool CreditCardValidator::checkLuhn(const std::string& cleaned) const {
    int sum = 0;
    bool alternate = false;

    for (int i = static_cast<int>(cleaned.length()) - 1; i >= 0; i--) {
        int digit = cleaned[i] - '0';

        if (alternate) {
            digit *= 2;
            if (digit > 9) {
                digit = (digit % 10) + 1;
            }
        }

        sum += digit;
        alternate = !alternate;
    }

    return (sum % 10 == 0);
}

bool CreditCardValidator::isValid(const std::string& cardNumber) const {
    std::string cleaned = cleanCardNumber(cardNumber);

    if (cleaned.length() < 13 || cleaned.length() > 19) {
        return false;
    }

    for (char c : cleaned) {
        if (!std::isdigit(c)) {
            return false;
        }
    }

    return checkLuhn(cleaned);
}

std::string CreditCardValidator::getCardType(const std::string& cardNumber) const {
    std::string cleaned = cleanCardNumber(cardNumber);
    if (cleaned.length() < 2) return "Unknown";

    if (isVisa(cardNumber)) return "Visa";
    if (isMasterCard(cardNumber)) return "MasterCard";
    if (isAmex(cardNumber)) return "American Express";

    if (cleaned.length() == 16 && cleaned.substr(0, 4) == "6011") return "Discover";
    if (cleaned.length() >= 16 && cleaned.substr(0, 2) == "62") return "UnionPay";

    return "Unknown";
}

bool CreditCardValidator::isVisa(const std::string& cardNumber) const {
    std::string cleaned = cleanCardNumber(cardNumber);
    return cleaned.length() == 16 && cleaned[0] == '4';
}

bool CreditCardValidator::isMasterCard(const std::string& cardNumber) const {
    std::string cleaned = cleanCardNumber(cardNumber);
    if (cleaned.length() != 16) return false;

    int prefix2 = std::stoi(cleaned.substr(0, 2));
    if (prefix2 >= 51 && prefix2 <= 55) return true;

    int prefix4 = std::stoi(cleaned.substr(0, 4));
    return prefix4 >= 2221 && prefix4 <= 2720;
}

bool CreditCardValidator::isAmex(const std::string& cardNumber) const {
    std::string cleaned = cleanCardNumber(cardNumber);
    if (cleaned.length() != 15) return false;
    return cleaned.substr(0, 2) == "34" || cleaned.substr(0, 2) == "37";
}

// ============== PasswordValidator ==============

int PasswordValidator::strength(const std::string& password) const {
    if (password.empty()) {
        return 0;
    }

    int score = 0;

    int len = static_cast<int>(password.length());
    if (len >= 8) score += 10;
    if (len >= 10) score += 10;
    if (len >= 12) score += 10;
    if (len >= 16) score += 10;

    bool hasLower = false, hasUpper = false, hasDigit = false, hasSpecial = false;
    std::unordered_set<char> uniqueChars;

    for (char c : password) {
        uniqueChars.insert(c);
        if (std::islower(c)) hasLower = true;
        else if (std::isupper(c)) hasUpper = true;
        else if (std::isdigit(c)) hasDigit = true;
        else hasSpecial = true;
    }

    if (hasLower) score += 10;
    if (hasUpper) score += 10;
    if (hasDigit) score += 10;
    if (hasSpecial) score += 15;

    double diversity = static_cast<double>(uniqueChars.size()) / len;
    if (diversity > 0.8) score += 10;
    else if (diversity > 0.6) score += 5;

    std::string lowerPwd = strUtils_.toLower(password);

    int consecutive = 0;
    for (size_t i = 1; i < password.length(); i++) {
        if (password[i] == password[i - 1] + 1 || password[i] == password[i - 1] - 1) {
            consecutive++;
        }
    }
    if (consecutive > 3) score -= 10;

    int repeats = 0;
    for (size_t i = 1; i < password.length(); i++) {
        if (password[i] == password[i - 1]) {
            repeats++;
        }
    }
    if (repeats > 2) score -= 10;

    std::vector<std::string> commonPatterns = {
        "password", "123456", "qwerty", "admin", "letmein",
        "welcome", "monkey", "dragon", "master", "abc123"
    };

    for (const auto& pattern : commonPatterns) {
        if (strUtils_.contains(lowerPwd, pattern)) {
            score -= 20;
            break;
        }
    }

    return std::max(0, std::min(100, score));
}

bool PasswordValidator::isValid(const std::string& password) const {
    if (static_cast<int>(password.length()) < minLength_) {
        return false;
    }
    return strength(password) >= minStrength_;
}

// ============== TypeValidator ==============

bool TypeValidator::isNumeric(const std::string& str) const {
    if (str.empty()) {
        return false;
    }

    std::string trimmed = strUtils_.trim(str);
    size_t start = 0;

    if (trimmed[0] == '-' || trimmed[0] == '+') {
        start = 1;
        if (trimmed.length() == 1) {
            return false;
        }
    }

    bool hasDot = false;
    bool hasDigit = false;

    for (size_t i = start; i < trimmed.length(); i++) {
        if (trimmed[i] == '.') {
            if (hasDot) return false;
            hasDot = true;
        } else if (std::isdigit(trimmed[i])) {
            hasDigit = true;
        } else {
            return false;
        }
    }

    return hasDigit;
}

bool TypeValidator::isInteger(const std::string& str) const {
    if (str.empty()) return false;

    std::string trimmed = strUtils_.trim(str);
    size_t start = 0;

    if (trimmed[0] == '-' || trimmed[0] == '+') {
        start = 1;
        if (trimmed.length() == 1) return false;
    }

    for (size_t i = start; i < trimmed.length(); i++) {
        if (!std::isdigit(trimmed[i])) {
            return false;
        }
    }

    return true;
}

bool TypeValidator::isAlpha(const std::string& str) const {
    if (str.empty()) {
        return false;
    }
    for (char c : str) {
        if (!std::isalpha(c)) {
            return false;
        }
    }
    return true;
}

bool TypeValidator::isAlphanumeric(const std::string& str) const {
    if (str.empty()) {
        return false;
    }
    for (char c : str) {
        if (!std::isalnum(c)) {
            return false;
        }
    }
    return true;
}

bool TypeValidator::isHexString(const std::string& str) const {
    if (str.empty()) return false;

    std::string check = str;
    if (strUtils_.startsWith(check, "0x") || strUtils_.startsWith(check, "0X")) {
        check = check.substr(2);
    }

    if (check.empty()) return false;

    for (char c : check) {
        if (!std::isxdigit(c)) {
            return false;
        }
    }
    return true;
}

bool TypeValidator::isBinaryString(const std::string& str) const {
    if (str.empty()) return false;

    std::string check = str;
    if (strUtils_.startsWith(check, "0b") || strUtils_.startsWith(check, "0B")) {
        check = check.substr(2);
    }

    if (check.empty()) return false;

    for (char c : check) {
        if (c != '0' && c != '1') {
            return false;
        }
    }
    return true;
}

// ============== RangeValidator ==============

bool RangeValidator::isInRange(int value, int min, int max) const {
    return value >= min && value <= max;
}

bool RangeValidator::isInRange(double value, double min, double max) const {
    return value >= min && value <= max;
}

bool RangeValidator::isValidLength(const std::string& str, size_t minLen, size_t maxLen) const {
    return str.length() >= minLen && str.length() <= maxLen;
}

// ============== ChineseValidator ==============

bool ChineseValidator::validateIDProvince(const std::string& provinceCode) const {
    static const std::set<std::string> validProvinces = {
        "11", "12", "13", "14", "15",
        "21", "22", "23",
        "31", "32", "33", "34", "35", "36", "37",
        "41", "42", "43", "44", "45", "46",
        "50", "51", "52", "53", "54",
        "61", "62", "63", "64", "65",
        "71", "81", "82", "83"
    };
    return validProvinces.find(provinceCode) != validProvinces.end();
}

bool ChineseValidator::validateIDChecksum(const std::string& id) const {
    if (id.length() != 18) return true;  // Only check 18-digit IDs

    static const int weights[] = {7, 9, 10, 5, 8, 4, 2, 1, 6, 3, 7, 9, 10, 5, 8, 4, 2};
    static const char checkCodes[] = {'1', '0', 'X', '9', '8', '7', '6', '5', '4', '3', '2'};

    int sum = 0;
    for (int i = 0; i < 17; i++) {
        int digit = id[i] - '0';
        sum += digit * weights[i];
    }

    int mod = sum % 11;
    char expectedCheck = checkCodes[mod];

    char actualCheck = id[17];
    if (actualCheck == 'x') {
        actualCheck = 'X';
    }

    return actualCheck == expectedCheck;
}

bool ChineseValidator::isValidChineseID(const std::string& id) const {
    if (id.empty()) {
        return false;
    }

    std::string trimmed = strUtils_.trim(id);

    if (trimmed.length() != 15 && trimmed.length() != 18) {
        return false;
    }

    for (size_t i = 0; i < trimmed.length() - 1; i++) {
        if (!std::isdigit(trimmed[i])) {
            return false;
        }
    }

    if (trimmed.length() == 18) {
        char last = trimmed[17];
        if (!std::isdigit(last) && last != 'X' && last != 'x') {
            return false;
        }
    } else {
        if (!std::isdigit(trimmed[14])) {
            return false;
        }
    }

    std::string provinceCode = trimmed.substr(0, 2);
    if (!validateIDProvince(provinceCode)) {
        return false;
    }

    int year, month, day;
    if (trimmed.length() == 15) {
        year = 1900 + std::stoi(trimmed.substr(6, 2));
        month = std::stoi(trimmed.substr(8, 2));
        day = std::stoi(trimmed.substr(10, 2));
    } else {
        year = std::stoi(trimmed.substr(6, 4));
        month = std::stoi(trimmed.substr(10, 2));
        day = std::stoi(trimmed.substr(12, 2));
    }

    if (year < 1900 || year > 2100) {
        return false;
    }

    if (!dateValidator_.isValidDate(year, month, day)) {
        return false;
    }

    if (!validateIDChecksum(trimmed)) {
        return false;
    }

    return true;
}

bool ChineseValidator::isValidChinesePhone(const std::string& phone) const {
    std::string trimmed = strUtils_.trim(phone);

    if (strUtils_.startsWith(trimmed, "+86")) {
        trimmed = trimmed.substr(3);
    } else if (strUtils_.startsWith(trimmed, "86")) {
        trimmed = trimmed.substr(2);
    }

    std::string cleaned;
    for (char c : trimmed) {
        if (std::isdigit(c)) {
            cleaned += c;
        } else if (c != ' ' && c != '-') {
            return false;
        }
    }

    if (cleaned.length() != 11) {
        return false;
    }

    if (cleaned[0] != '1') {
        return false;
    }

    if (cleaned[1] < '3' || cleaned[1] > '9') {
        return false;
    }

    return true;
}

}  // namespace validate
