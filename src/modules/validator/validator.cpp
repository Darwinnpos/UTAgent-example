/**
 * validator.cpp - 数据验证器实现
 */

#include "validator.h"

#include <regex>

namespace mylib {

Validator& Validator::instance() {
    static Validator inst;
    return inst;
}

Validator::Validator() : strict_level_(StrictLevel::Normal) {}

Validator::~Validator() = default;

void Validator::setStrictLevel(StrictLevel level) {
    strict_level_ = level;
}

Validator::StrictLevel Validator::getStrictLevel() const {
    return strict_level_;
}

Validator::Result Validator::validate(const std::string& input, Type type) {
    switch (type) {
        case Type::Email:
            return validateEmail(input);
        case Type::Phone:
            return validatePhone(input);
        case Type::URL:
            return validateURL(input);
        case Type::Custom:
            return Result::Skipped;
    }
    return Result::Invalid;
}

Validator::Result Validator::validateEmail(const std::string& email) {
    if (email.empty()) {
        return Result::Invalid;
    }

    // 简单验证：包含 @ 符号
    if (email.find('@') == std::string::npos) {
        return Result::Invalid;
    }

    // 严格模式：使用正则
    if (strict_level_ == StrictLevel::Strict) {
        std::regex pattern(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
        if (!std::regex_match(email, pattern)) {
            return Result::Warning;
        }
    }

    return Result::Valid;
}

Validator::Result Validator::validatePhone(const std::string& phone) {
    if (phone.empty()) {
        return Result::Invalid;
    }

    // 检查是否只包含数字和可选的前缀符号
    bool has_digits = false;
    for (size_t i = 0; i < phone.size(); ++i) {
        char c = phone[i];
        if (c >= '0' && c <= '9') {
            has_digits = true;
        } else if (i == 0 && (c == '+' || c == '-')) {
            continue;
        } else if (c == '-' || c == ' ') {
            continue;
        } else {
            return Result::Invalid;
        }
    }

    if (!has_digits) {
        return Result::Invalid;
    }

    // 严格模式：检查长度
    if (strict_level_ == StrictLevel::Strict && phone.size() < 10) {
        return Result::Warning;
    }

    return Result::Valid;
}

Validator::Result Validator::validateURL(const std::string& url) {
    if (url.empty()) {
        return Result::Invalid;
    }

    // 简单检查：以 http:// 或 https:// 开头
    if (url.find("http://") != 0 && url.find("https://") != 0) {
        if (strict_level_ == StrictLevel::Loose) {
            return Result::Warning;
        }
        return Result::Invalid;
    }

    return Result::Valid;
}

std::vector<Validator::Result> Validator::validateBatch(
    const std::vector<std::string>& inputs,
    Type type
) {
    std::vector<Result> results;
    results.reserve(inputs.size());
    for (const auto& input : inputs) {
        results.push_back(validate(input, type));
    }
    return results;
}

}  // namespace mylib
