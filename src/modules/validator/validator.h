/**
 * validator.h - 数据验证器
 *
 * 测试场景：
 * - 单例模式
 * - 多级嵌套枚举
 */

#ifndef SRC_MODULES_VALIDATOR_VALIDATOR_H
#define SRC_MODULES_VALIDATOR_VALIDATOR_H

#include "../../common/macros.h"

#include <string>
#include <vector>

namespace mylib {

/**
 * Validator - 数据验证器（单例模式 + 嵌套枚举）
 */
class Validator {
public:
    // 嵌套枚举：验证结果
    enum class Result {
        Valid = 0,
        Invalid = 1,
        Warning = 2,
        Skipped = 3
    };

    // 嵌套枚举：验证类型
    enum class Type {
        Email,
        Phone,
        URL,
        Custom
    };

    // 嵌套枚举：严格级别
    enum class StrictLevel {
        Loose = 0,
        Normal = 1,
        Strict = 2
    };

    // 单例访问
    static Validator& instance();

    MYLIB_DISALLOW_COPY_AND_MOVE(Validator);

    // 配置
    void setStrictLevel(StrictLevel level);
    StrictLevel getStrictLevel() const;

    // 验证方法
    Result validate(const std::string& input, Type type);
    Result validateEmail(const std::string& email);
    Result validatePhone(const std::string& phone);
    Result validateURL(const std::string& url);

    // 批量验证
    std::vector<Result> validateBatch(const std::vector<std::string>& inputs, Type type);

private:
    Validator();
    ~Validator();

    StrictLevel strict_level_;
};

}  // namespace mylib

#endif  // SRC_MODULES_VALIDATOR_VALIDATOR_H
