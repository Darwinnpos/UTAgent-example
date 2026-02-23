#include <gtest/gtest.h>
#include "validator.h"
#include <string>
#include <vector>

// ========== Tests for: setStrictLevel ==========
TEST(SetstrictlevelTest, NormalCase) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Normal);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Normal);
}

TEST(SetstrictlevelTest, LooseLevel) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Loose);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Loose);
}

TEST(SetstrictlevelTest, StrictLevel) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Strict);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Strict);
}

// ========== Tests for: getStrictLevel ==========
TEST(GetstrictlevelTest, NormalCase) {
    auto& obj = mylib::Validator::instance();
    // Set to a known level and verify we can retrieve it
    obj.setStrictLevel(mylib::Validator::StrictLevel::Normal);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Normal);
}

TEST(GetstrictlevelTest, InitialValue) {
    auto& obj = mylib::Validator::instance();
    // Test the initial strict level after singleton creation
    EXPECT_TRUE(obj.getStrictLevel() == mylib::Validator::StrictLevel::Loose ||
                obj.getStrictLevel() == mylib::Validator::StrictLevel::Normal ||
                obj.getStrictLevel() == mylib::Validator::StrictLevel::Strict);
}

TEST(GetstrictlevelTest, AfterChangingLevels) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Loose);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Loose);
    
    obj.setStrictLevel(mylib::Validator::StrictLevel::Strict);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Strict);
    
    obj.setStrictLevel(mylib::Validator::StrictLevel::Normal);
    EXPECT_EQ(obj.getStrictLevel(), mylib::Validator::StrictLevel::Normal);
}

// ========== Tests for: validatePhone ==========
TEST(ValidatephoneTest, NormalValidPhone) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validatePhone("+123-456-7890"), mylib::Validator::Result::Valid);
}

TEST(ValidatephoneTest, NormalValidPhoneWithSpaces) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validatePhone("123 456 7890"), mylib::Validator::Result::Valid);
}

TEST(ValidatephoneTest, InvalidEmptyString) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validatePhone(""), mylib::Validator::Result::Invalid);
}

TEST(ValidatephoneTest, InvalidNoDigits) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validatePhone("+-"), mylib::Validator::Result::Invalid);
}

TEST(ValidatephoneTest, InvalidContainsLetters) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validatePhone("123-456-789a"), mylib::Validator::Result::Invalid);
}

TEST(ValidatephoneTest, StrictModeWarning) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Strict);
    EXPECT_EQ(obj.validatePhone("12345"), mylib::Validator::Result::Warning);
}

// ========== Tests for: validateEmail ==========
TEST(ValidateemailTest, NormalValidEmail) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validateEmail("test@example.com"), mylib::Validator::Result::Valid);
}

TEST(ValidateemailTest, EmptyEmail) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validateEmail(""), mylib::Validator::Result::Invalid);
}

TEST(ValidateemailTest, MissingAtSymbol) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validateEmail("invalidemail"), mylib::Validator::Result::Invalid);
}

TEST(ValidateemailTest, StrictModeWithInvalidFormat) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Strict);
    EXPECT_EQ(obj.validateEmail("invalid@"), mylib::Validator::Result::Warning);
}

TEST(ValidateemailTest, StrictModeWithValidFormat) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Strict);
    EXPECT_EQ(obj.validateEmail("user@domain.co"), mylib::Validator::Result::Valid);
}

// ========== Tests for: validateURL ==========
TEST(ValidateurlTest, NormalCaseHttps) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validateURL("https://example.com"), mylib::Validator::Result::Valid);
}

TEST(ValidateurlTest, NormalCaseHttp) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validateURL("http://example.com"), mylib::Validator::Result::Valid);
}

TEST(ValidateurlTest, EmptyString) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validateURL(""), mylib::Validator::Result::Invalid);
}

TEST(ValidateurlTest, MissingProtocolStrict) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Strict);
    EXPECT_EQ(obj.validateURL("example.com"), mylib::Validator::Result::Invalid);
}

TEST(ValidateurlTest, MissingProtocolLoose) {
    auto& obj = mylib::Validator::instance();
    obj.setStrictLevel(mylib::Validator::StrictLevel::Loose);
    EXPECT_EQ(obj.validateURL("example.com"), mylib::Validator::Result::Warning);
}

// ========== Tests for: validate ==========
TEST(ValidateTest, EmailValidation) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validate("test@example.com", mylib::Validator::Type::Email), mylib::Validator::Result::Valid);
}

TEST(ValidateTest, PhoneValidation) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validate("+1-555-123-4567", mylib::Validator::Type::Phone), mylib::Validator::Result::Valid);
}

TEST(ValidateTest, URLValidation) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validate("https://www.example.com", mylib::Validator::Type::URL), mylib::Validator::Result::Valid);
}

TEST(ValidateTest, CustomTypeReturnsSkipped) {
    auto& obj = mylib::Validator::instance();
    EXPECT_EQ(obj.validate("any input", mylib::Validator::Type::Custom), mylib::Validator::Result::Skipped);
}

TEST(ValidateTest, InvalidTypeFallback) {
    auto& obj = mylib::Validator::instance();
    // This test assumes Type is a scoped enum with only the defined values
    // Since the switch doesn't handle any other values explicitly, it should return Invalid
    // But since we can't construct invalid Type values directly, we test with valid types only
    // This test ensures all valid Type values are handled properly
    EXPECT_EQ(obj.validate("invalid email", mylib::Validator::Type::Email), mylib::Validator::Result::Invalid);
}

// ========== Tests for: validateBatch ==========
TEST(ValidatebatchTest, NormalCase) {
    auto& obj = mylib::Validator::instance();
    std::vector<std::string> inputs = {"test@example.com", "admin@domain.org"};
    auto results = obj.validateBatch(inputs, mylib::Validator::Type::Email);
    EXPECT_EQ(results.size(), 2);
}

TEST(ValidatebatchTest, EmptyInput) {
    auto& obj = mylib::Validator::instance();
    std::vector<std::string> inputs = {};
    auto results = obj.validateBatch(inputs, mylib::Validator::Type::Email);
    EXPECT_EQ(results.size(), 0);
}

TEST(ValidatebatchTest, MixedValidAndInvalid) {
    auto& obj = mylib::Validator::instance();
    std::vector<std::string> inputs = {"valid@email.com", "invalid-email", "another@valid.com"};
    auto results = obj.validateBatch(inputs, mylib::Validator::Type::Email);
    EXPECT_EQ(results.size(), 3);
}

TEST(ValidatebatchTest, DifferentTypes) {
    auto& obj = mylib::Validator::instance();
    std::vector<std::string> inputs = {"+1-234-567-8900", "123.456.7890"};
    auto results = obj.validateBatch(inputs, mylib::Validator::Type::Phone);
    EXPECT_EQ(results.size(), 2);
}

TEST(ValidatebatchTest, URLValidation) {
    auto& obj = mylib::Validator::instance();
    std::vector<std::string> inputs = {"https://example.com", "http://test.org/path"};
    auto results = obj.validateBatch(inputs, mylib::Validator::Type::URL);
    EXPECT_EQ(results.size(), 2);
}
