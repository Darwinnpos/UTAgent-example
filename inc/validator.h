/**
 * validator.h - Data validation utility classes
 */

#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>
#include "string_utils.h"
#include "converter.h"

namespace validate {

/**
 * FormatValidator - Validates common formats (email, phone, IP, URL, etc.)
 */
class FormatValidator {
public:
    FormatValidator() = default;
    ~FormatValidator() = default;

    bool isValidEmail(const std::string& email) const;
    bool isValidPhone(const std::string& phone) const;
    bool isValidIP(const std::string& ip) const;
    bool isValidIPv6(const std::string& ip) const;
    bool isValidURL(const std::string& url) const;

private:
    strutil::StringUtils strUtils_;
};

/**
 * DateTimeValidator - Validates dates and times.
 */
class DateTimeValidator {
public:
    DateTimeValidator() = default;
    ~DateTimeValidator() = default;

    bool isValidDate(int year, int month, int day) const;
    bool isValidTime(int hour, int minute, int second) const;
    bool isLeapYear(int year) const;
    int daysInMonth(int year, int month) const;
};

/**
 * CreditCardValidator - Validates credit card numbers using Luhn algorithm.
 */
class CreditCardValidator {
public:
    CreditCardValidator() = default;
    ~CreditCardValidator() = default;

    bool isValid(const std::string& cardNumber) const;
    std::string getCardType(const std::string& cardNumber) const;
    bool isVisa(const std::string& cardNumber) const;
    bool isMasterCard(const std::string& cardNumber) const;
    bool isAmex(const std::string& cardNumber) const;

private:
    bool checkLuhn(const std::string& cleaned) const;
    std::string cleanCardNumber(const std::string& cardNumber) const;
};

/**
 * PasswordValidator - Validates password strength.
 */
class PasswordValidator {
public:
    PasswordValidator() = default;
    ~PasswordValidator() = default;

    bool isValid(const std::string& password) const;
    int strength(const std::string& password) const;  // Returns 0-100

    // Configuration
    void setMinLength(int length) { minLength_ = length; }
    void setMinStrength(int strength) { minStrength_ = strength; }
    void setRequireSpecialChar(bool require) { requireSpecial_ = require; }

private:
    int minLength_ = 8;
    int minStrength_ = 40;
    bool requireSpecial_ = false;
    strutil::StringUtils strUtils_;
};

/**
 * TypeValidator - Validates string types (numeric, alpha, etc.)
 */
class TypeValidator {
public:
    TypeValidator() = default;
    ~TypeValidator() = default;

    bool isNumeric(const std::string& str) const;
    bool isInteger(const std::string& str) const;
    bool isAlpha(const std::string& str) const;
    bool isAlphanumeric(const std::string& str) const;
    bool isHexString(const std::string& str) const;
    bool isBinaryString(const std::string& str) const;

private:
    strutil::StringUtils strUtils_;
};

/**
 * RangeValidator - Validates value ranges.
 */
class RangeValidator {
public:
    RangeValidator() = default;
    ~RangeValidator() = default;

    bool isInRange(int value, int min, int max) const;
    bool isInRange(double value, double min, double max) const;
    bool isValidLength(const std::string& str, size_t minLen, size_t maxLen) const;
};

/**
 * ChineseValidator - China-specific validations.
 */
class ChineseValidator {
public:
    ChineseValidator() = default;
    ~ChineseValidator() = default;

    bool isValidChineseID(const std::string& id) const;
    bool isValidChinesePhone(const std::string& phone) const;

private:
    bool validateIDChecksum(const std::string& id) const;
    bool validateIDProvince(const std::string& provinceCode) const;
    strutil::StringUtils strUtils_;
    DateTimeValidator dateValidator_;
};

/**
 * Validator - Unified interface for all validators.
 */
class Validator {
public:
    Validator() = default;
    ~Validator() = default;

    // Access individual validators
    const FormatValidator& format() const { return formatValidator_; }
    const DateTimeValidator& dateTime() const { return dateTimeValidator_; }
    const CreditCardValidator& creditCard() const { return creditCardValidator_; }
    const PasswordValidator& password() const { return passwordValidator_; }
    const TypeValidator& type() const { return typeValidator_; }
    const RangeValidator& range() const { return rangeValidator_; }
    const ChineseValidator& chinese() const { return chineseValidator_; }

    // Mutable access for configuration
    PasswordValidator& passwordConfig() { return passwordValidator_; }

private:
    FormatValidator formatValidator_;
    DateTimeValidator dateTimeValidator_;
    CreditCardValidator creditCardValidator_;
    PasswordValidator passwordValidator_;
    TypeValidator typeValidator_;
    RangeValidator rangeValidator_;
    ChineseValidator chineseValidator_;
};

}  // namespace validate

#endif  // VALIDATOR_H
