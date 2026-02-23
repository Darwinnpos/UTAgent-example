#include <gtest/gtest.h>
#include <stdexcept>
#include "modern_cpp.h"
#include <string>
#include <tuple>
#include <memory>
#include <vector>
#include <optional>

// ========== Tests for: stringToColor ==========
TEST(StringToColorTest, NormalCaseRed) {
    EXPECT_EQ(modern::stringToColor("Red"), modern::Color::Red);
}

TEST(StringToColorTest, NormalCaseGreen) {
    EXPECT_EQ(modern::stringToColor("Green"), modern::Color::Green);
}

TEST(StringToColorTest, NormalCaseBlue) {
    EXPECT_EQ(modern::stringToColor("Blue"), modern::Color::Blue);
}

TEST(StringToColorTest, NormalCaseYellow) {
    EXPECT_EQ(modern::stringToColor("Yellow"), modern::Color::Yellow);
}

TEST(StringToColorTest, InvalidColor) {
    EXPECT_THROW(modern::stringToColor("Purple"), std::invalid_argument);
}

// ========== Tests for: hasPermission ==========
TEST(HaspermissionTest, NoPermission) {
    EXPECT_EQ(modern::hasPermission(modern::Permission::None, modern::Permission::Read), false);
}

TEST(HaspermissionTest, SinglePermissionMatch) {
    EXPECT_EQ(modern::hasPermission(modern::Permission::Read, modern::Permission::Read), true);
}

TEST(HaspermissionTest, SinglePermissionNoMatch) {
    EXPECT_EQ(modern::hasPermission(modern::Permission::Write, modern::Permission::Read), false);
}

TEST(HaspermissionTest, CombinedPermissionsWithMatch) {
    EXPECT_EQ(modern::hasPermission(modern::Permission::All, modern::Permission::Read), true);
}

TEST(HaspermissionTest, CombinedPermissionsWithoutMatch) {
    EXPECT_EQ(modern::hasPermission(modern::Permission::Read, modern::Permission::Write), false);
}

// ========== Tests for: resize ==========
TEST(ResizeTest, NormalCase_GrowBuffer) {
    modern::Buffer obj(5);
    obj.resize(10);
    EXPECT_EQ(obj.size(), 10);
}

TEST(ResizeTest, NormalCase_ShrinkBuffer) {
    modern::Buffer obj(10);
    obj.resize(5);
    EXPECT_EQ(obj.size(), 5);
}

TEST(ResizeTest, SameSize) {
    modern::Buffer obj(7);
    obj.resize(7);
    EXPECT_EQ(obj.size(), 7);
}

TEST(ResizeTest, EmptyToNonEmpty) {
    modern::Buffer obj;
    obj.resize(5);
    EXPECT_EQ(obj.size(), 5);
    EXPECT_FALSE(obj.empty());
}

TEST(ResizeTest, NonEmptyToEmpty) {
    modern::Buffer obj(5);
    obj.resize(0);
    EXPECT_EQ(obj.size(), 0);
    EXPECT_TRUE(obj.empty());
}

// ========== Tests for: clear ==========
TEST(ClearTest, NormalCase) {
    modern::Buffer obj(10);
    obj.clear();
    EXPECT_TRUE(obj.empty());
    EXPECT_EQ(obj.size(), 0);
}

TEST(ClearTest, AlreadyEmpty) {
    modern::Buffer obj;
    obj.clear();
    EXPECT_TRUE(obj.empty());
    EXPECT_EQ(obj.size(), 0);
}

TEST(ClearTest, MultipleClears) {
    modern::Buffer obj(5);
    obj.clear();
    obj.clear();
    obj.clear();
    EXPECT_TRUE(obj.empty());
    EXPECT_EQ(obj.size(), 0);
}

// ========== Tests for: swap ==========
TEST(SwapTest, NormalCase) {
    modern::Buffer buf1(10);
    modern::Buffer buf2(20);
    
    size_t buf1SizeBefore = buf1.size();
    size_t buf2SizeBefore = buf2.size();
    
    buf1.swap(buf2);
    
    EXPECT_EQ(buf1.size(), buf2SizeBefore);
    EXPECT_EQ(buf2.size(), buf1SizeBefore);
}

TEST(SwapTest, SelfSwap) {
    modern::Buffer buf(15);
    size_t sizeBefore = buf.size();
    
    buf.swap(buf);
    
    EXPECT_EQ(buf.size(), sizeBefore);
}

TEST(SwapTest, EmptyBuffers) {
    modern::Buffer buf1;
    modern::Buffer buf2;
    
    buf1.swap(buf2);
    
    EXPECT_TRUE(buf1.empty());
    EXPECT_TRUE(buf2.empty());
}

TEST(SwapTest, OneEmptyOneNonEmpty) {
    modern::Buffer buf1(25);
    modern::Buffer buf2;
    
    size_t buf1SizeBefore = buf1.size();
    
    buf1.swap(buf2);
    
    EXPECT_TRUE(buf1.empty());
    EXPECT_EQ(buf2.size(), buf1SizeBefore);
}

// ========== Tests for: fill ==========
TEST(FillTest, NormalCase) {
    modern::Buffer buf(10);
    buf.fill('A');
    for (size_t i = 0; i < buf.size(); ++i) {
        EXPECT_EQ(buf[i], 'A');
    }
}

TEST(FillTest, EmptyBuffer) {
    modern::Buffer buf;
    buf.fill('X');
    EXPECT_TRUE(buf.empty());
}

TEST(FillTest, ZeroCapacityBuffer) {
    modern::Buffer buf(0);
    buf.fill('Z');
    EXPECT_EQ(buf.size(), 0u);
}

TEST(FillTest, LargeBufferFill) {
    modern::Buffer buf(100);
    buf.fill('B');
    for (size_t i = 0; i < buf.size(); ++i) {
        EXPECT_EQ(buf[i], 'B');
    }
}

TEST(FillTest, DifferentCharacterValues) {
    modern::Buffer buf(5);
    buf.fill('\0');
    EXPECT_EQ(buf[0], '\0');
    buf.fill('1');
    EXPECT_EQ(buf[0], '1');
}

// ========== Tests for: decrement ==========
TEST(DecrementTest, NormalCase) {
    modern::Counter obj;
    obj.increment();
    EXPECT_EQ(obj.value(), 1);
    obj.decrement();
    EXPECT_EQ(obj.value(), 0);
}

TEST(DecrementTest, MultipleIncrementsAndDecrement) {
    modern::Counter obj;
    obj.increment();
    obj.increment();
    obj.increment();
    EXPECT_EQ(obj.value(), 3);
    obj.decrement();
    EXPECT_EQ(obj.value(), 2);
    obj.decrement();
    EXPECT_EQ(obj.value(), 1);
}

TEST(DecrementTest, EdgeCaseZeroValue) {
    modern::Counter obj;
    EXPECT_EQ(obj.value(), 0);
    obj.decrement();
    EXPECT_EQ(obj.value(), 0);
}

TEST(DecrementTest, NamedCounterDecrement) {
    modern::Counter obj("test_counter");
    obj.increment();
    obj.increment();
    EXPECT_EQ(obj.value(), 2);
    obj.decrement();
    EXPECT_EQ(obj.value(), 1);
    EXPECT_EQ(obj.name(), "test_counter");
}

// ========== Tests for: colorToString ==========
TEST(ColortostringTest, RedColor) {
    EXPECT_EQ(modern::colorToString(modern::Color::Red), "Red");
}

TEST(ColortostringTest, GreenColor) {
    EXPECT_EQ(modern::colorToString(modern::Color::Green), "Green");
}

TEST(ColortostringTest, BlueColor) {
    EXPECT_EQ(modern::colorToString(modern::Color::Blue), "Blue");
}

TEST(ColortostringTest, YellowColor) {
    EXPECT_EQ(modern::colorToString(modern::Color::Yellow), "Yellow");
}

TEST(ColortostringTest, UnknownColor) {
    EXPECT_EQ(modern::colorToString(static_cast<modern::Color>(-1)), "Unknown");
}

// ========== Tests for: resetCounters ==========
TEST(ResetcountersTest, NormalCase) {
    // Create some buffers to increment counters
    modern::Buffer buf1(10);
    modern::Buffer buf2(buf1);  // increments copyCount_
    modern::Buffer buf3(std::move(buf1));  // increments moveCount_
    
    // Verify counters are non-zero
    EXPECT_GT(modern::Buffer::copyCount(), 0);
    EXPECT_GT(modern::Buffer::moveCount(), 0);
    
    // Reset counters
    modern::Buffer::resetCounters();
    
    // Verify counters are reset to zero
    EXPECT_EQ(modern::Buffer::copyCount(), 0);
    EXPECT_EQ(modern::Buffer::moveCount(), 0);
    EXPECT_EQ(modern::Buffer::instanceCount(), 3);  // buf1, buf2, and buf3 still exist
}

TEST(ResetcountersTest, WhenCountersAlreadyZero) {
    // Ensure counters start at zero by creating fresh objects if needed
    // Reset counters when they're already zero
    modern::Buffer::resetCounters();
    
    // Verify counters remain zero
    EXPECT_EQ(modern::Buffer::copyCount(), 0);
    EXPECT_EQ(modern::Buffer::moveCount(), 0);
}

// ========== Tests for: resetGlobalStats ==========
TEST(ResetglobalstatsTest, NormalCase) {
    // First, create some counters to populate global stats
    modern::Counter c1;
    modern::Counter c2;
    c1.increment();
    c1.increment();
    c2.increment();
    
    // Verify stats are non-zero
    EXPECT_GT(modern::Counter::totalIncrements(), 0);
    
    // Reset global stats
    modern::Counter::resetGlobalStats();
    
    // After reset, totalIncrements_ should be 0
    EXPECT_EQ(modern::Counter::totalIncrements(), 0);
}

TEST(ResetglobalstatsTest, MultipleResetCalls) {
    // Call resetGlobalStats multiple times consecutively
    modern::Counter::resetGlobalStats();
    modern::Counter::resetGlobalStats();
    modern::Counter::resetGlobalStats();
    
    // Should remain at 0
    EXPECT_EQ(modern::Counter::totalIncrements(), 0);
}

TEST(ResetglobalstatsTest, ResetWithNamedCounters) {
    // Create named counters
    auto c1 = modern::Counter::createNamed("test", 1);
    auto c2 = modern::Counter::createNamed("test", 2);
    
    // Increment them
    c1.increment();
    c2.increment();
    c2.increment();
    
    // Verify total increments
    EXPECT_EQ(modern::Counter::totalIncrements(), 3);
    
    // Reset and verify
    modern::Counter::resetGlobalStats();
    EXPECT_EQ(modern::Counter::totalIncrements(), 0);
}

// ========== Tests for: createNamed ==========
TEST(CreatenamedTest, NormalCase) {
    auto result = modern::Counter::createNamed("test", 1);
    EXPECT_EQ(result.name(), "test_1");
}

TEST(CreatenamedTest, DifferentId) {
    auto result = modern::Counter::createNamed("item", 42);
    EXPECT_EQ(result.name(), "item_42");
}

TEST(CreatenamedTest, ZeroId) {
    auto result = modern::Counter::createNamed("counter", 0);
    EXPECT_EQ(result.name(), "counter_0");
}

TEST(CreatenamedTest, NegativeId) {
    auto result = modern::Counter::createNamed("counter", -1);
    EXPECT_EQ(result.name(), "counter_-1");
}

// ========== Tests for: validateInput ==========
TEST(ValidateinputTest, EmptyString) {
    auto result = modern::validateInput("");
    EXPECT_EQ(result.first, false);
    EXPECT_EQ(result.second, "Input is empty");
}

TEST(ValidateinputTest, NormalValidCase) {
    auto result = modern::validateInput("Hello, World!");
    EXPECT_EQ(result.first, true);
    EXPECT_EQ(result.second, "Valid");
}

TEST(ValidateinputTest, InputTooLong) {
    std::string longInput(101, 'a');
    auto result = modern::validateInput(longInput);
    EXPECT_EQ(result.first, false);
    EXPECT_EQ(result.second, "Input too long");
}

TEST(ValidateinputTest, Exactly100Characters) {
    std::string input(100, 'x');
    auto result = modern::validateInput(input);
    EXPECT_EQ(result.first, true);
    EXPECT_EQ(result.second, "Valid");
}

TEST(ValidateinputTest, InputWithSpaces) {
    auto result = modern::validateInput("  test input  ");
    EXPECT_EQ(result.first, true);
    EXPECT_EQ(result.second, "Valid");
}

// ========== Tests for: getMultipleValues ==========
TEST(GetmultiplevaluesTest, NormalCase) {
    auto result = modern::getMultipleValues();
    EXPECT_EQ(std::get<0>(result), 42);
    EXPECT_DOUBLE_EQ(std::get<1>(result), 3.14);
    EXPECT_EQ(std::get<2>(result), "hello");
}

TEST(GetmultiplevaluesTest, ConsistentCallResult) {
    auto result1 = modern::getMultipleValues();
    auto result2 = modern::getMultipleValues();
    EXPECT_EQ(std::get<0>(result1), std::get<0>(result2));
    EXPECT_DOUBLE_EQ(std::get<1>(result1), std::get<1>(result2));
    EXPECT_EQ(std::get<2>(result1), std::get<2>(result2));
}

TEST(GetmultiplevaluesTest, TupleStructure) {
    auto result = modern::getMultipleValues();
    static_assert(std::is_same_v<decltype(result), std::tuple<int, double, std::string>>, 
                  "Return type should be std::tuple<int, double, std::string>");
}

// ========== Tests for: createUnique ==========
TEST(CreateuniqueTest, NormalCase) {
    auto result = modern::Counter::createUnique("test_counter");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->name(), "test_counter");
    EXPECT_EQ(result->value(), 0);
}

TEST(CreateuniqueTest, EmptyName) {
    auto result = modern::Counter::createUnique("");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->name(), "");
}

TEST(CreateuniqueTest, SpecialCharactersInName) {
    auto result = modern::Counter::createUnique("counter_123!@#");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->name(), "counter_123!@#");
}

TEST(CreateuniqueTest, LongName) {
    std::string long_name(1000, 'x');
    auto result = modern::Counter::createUnique(long_name);
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->name(), long_name);
}

// ========== Tests for: findMinMax ==========
TEST(FindminmaxTest, NormalCase) {
    std::vector<int> values = {3, 1, 4, 1, 5, 9, 2, 6};
    auto result = modern::findMinMax(values);
    EXPECT_EQ(result.min, 1);
    EXPECT_EQ(result.max, 9);
}

TEST(FindminmaxTest, SingleElement) {
    std::vector<int> values = {42};
    auto result = modern::findMinMax(values);
    EXPECT_EQ(result.min, 42);
    EXPECT_EQ(result.max, 42);
}

TEST(FindminmaxTest, EmptyVector) {
    std::vector<int> values = {};
    auto result = modern::findMinMax(values);
    EXPECT_EQ(result.min, 0);
    EXPECT_EQ(result.max, 0);
}

TEST(FindminmaxTest, AllSameElements) {
    std::vector<int> values = {7, 7, 7, 7};
    auto result = modern::findMinMax(values);
    EXPECT_EQ(result.min, 7);
    EXPECT_EQ(result.max, 7);
}

TEST(FindminmaxTest, NegativeValues) {
    std::vector<int> values = {-5, -2, -8, -1};
    auto result = modern::findMinMax(values);
    EXPECT_EQ(result.min, -8);
    EXPECT_EQ(result.max, -1);
}

// ========== Tests for: computeResult ==========
TEST(ComputeresultTest, NegativeInput) {
    auto result = modern::computeResult(-1);
    EXPECT_EQ(result.success, false);
    EXPECT_EQ(result.value, 0);
    EXPECT_EQ(result.message, "Negative input not allowed");
}

TEST(ComputeresultTest, ZeroInput) {
    auto result = modern::computeResult(0);
    EXPECT_EQ(result.success, true);
    EXPECT_EQ(result.value, 0);
    EXPECT_EQ(result.message, "Success");
}

TEST(ComputeresultTest, NormalCase) {
    auto result = modern::computeResult(50);
    EXPECT_EQ(result.success, true);
    EXPECT_EQ(result.value, 100);
    EXPECT_EQ(result.message, "Success");
}

TEST(ComputeresultTest, MaximumInput) {
    auto result = modern::computeResult(100);
    EXPECT_EQ(result.success, true);
    EXPECT_EQ(result.value, 200);
    EXPECT_EQ(result.message, "Success");
}

TEST(ComputeresultTest, ExceedsMaximum) {
    auto result = modern::computeResult(101);
    EXPECT_EQ(result.success, false);
    EXPECT_EQ(result.value, 0);
    EXPECT_EQ(result.message, "Input exceeds maximum");
}

// ========== Tests for: parseInt ==========
TEST(ParseintTest, NormalCasePositive) {
    auto result = modern::OptionalDemo::parseInt("123");
    EXPECT_EQ(result.value(), 123);
}

TEST(ParseintTest, NormalCaseNegative) {
    auto result = modern::OptionalDemo::parseInt("-456");
    EXPECT_EQ(result.value(), -456);
}

TEST(ParseintTest, EmptyString) {
    auto result = modern::OptionalDemo::parseInt("");
    EXPECT_EQ(result.has_value(), false);
}

TEST(ParseintTest, InvalidCharacters) {
    auto result = modern::OptionalDemo::parseInt("abc");
    EXPECT_EQ(result.has_value(), false);
}

TEST(ParseintTest, MixedContent) {
    auto result = modern::OptionalDemo::parseInt("123abc");
    EXPECT_EQ(result.has_value(), false);
}

// ========== Tests for: parseDouble ==========
TEST(ParsedoubleTest, ValidIntegerString) {
    auto result = modern::OptionalDemo::parseDouble("123");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(*result, 123.0);
}

TEST(ParsedoubleTest, ValidDecimalString) {
    auto result = modern::OptionalDemo::parseDouble("123.45");
    EXPECT_TRUE(result.has_value());
    EXPECT_NEAR(*result, 123.45, 1e-10);
}

TEST(ParsedoubleTest, NegativeNumber) {
    auto result = modern::OptionalDemo::parseDouble("-45.67");
    EXPECT_TRUE(result.has_value());
    EXPECT_NEAR(*result, -45.67, 1e-10);
}

TEST(ParsedoubleTest, EmptyString) {
    auto result = modern::OptionalDemo::parseDouble("");
    EXPECT_FALSE(result.has_value());
}

TEST(ParsedoubleTest, InvalidStringWithNonNumericCharacters) {
    auto result = modern::OptionalDemo::parseDouble("123abc");
    EXPECT_FALSE(result.has_value());
}

TEST(ParsedoubleTest, ScientificNotation) {
    auto result = modern::OptionalDemo::parseDouble("1.23e4");
    EXPECT_TRUE(result.has_value());
    EXPECT_NEAR(*result, 12300.0, 1e-6);
}

// ========== Tests for: setConfig ==========
TEST(SetconfigTest, NormalCase_AddNewKey) {
    modern::OptionalDemo obj;
    std::optional<std::string> value = std::make_optional(std::string("test_value"));
    obj.setConfig("new_key", value);
    auto result = obj.getConfig("new_key");
    EXPECT_EQ(result, value);
}

TEST(SetconfigTest, NormalCase_UpdateExistingKey) {
    modern::OptionalDemo obj;
    std::optional<std::string> initial_value = std::make_optional(std::string("initial"));
    obj.setConfig("existing_key", initial_value);
    
    std::optional<std::string> updated_value = std::make_optional(std::string("updated"));
    obj.setConfig("existing_key", updated_value);
    
    auto result = obj.getConfig("existing_key");
    EXPECT_EQ(result, updated_value);
}

TEST(SetconfigTest, EdgeCase_EmptyStringKey) {
    modern::OptionalDemo obj;
    std::optional<std::string> value = std::make_optional(std::string("value"));
    obj.setConfig("", value);
    auto result = obj.getConfig("");
    EXPECT_EQ(result, value);
}

TEST(SetconfigTest, EdgeCase_EmptyStringValue) {
    modern::OptionalDemo obj;
    std::optional<std::string> value = std::make_optional(std::string(""));
    obj.setConfig("key", value);
    auto result = obj.getConfig("key");
    EXPECT_EQ(result, value);
}

TEST(SetconfigTest, EdgeCase_ClearValueWithNullopt) {
    modern::OptionalDemo obj;
    std::optional<std::string> initial_value = std::make_optional(std::string("initial"));
    obj.setConfig("key", initial_value);
    
    obj.setConfig("key", std::nullopt);
    auto result = obj.getConfig("key");
    EXPECT_EQ(result, std::optional<std::string>());
}

// ========== Tests for: getConfig ==========
TEST(GetconfigTest, NormalCase_ConfigExists) {
    modern::OptionalDemo obj;
    obj.setConfig("timeout", std::optional<std::string>("30"));
    auto result = obj.getConfig("timeout");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(*result, "30");
}

TEST(GetconfigTest, NormalCase_ConfigNotFound) {
    modern::OptionalDemo obj;
    obj.setConfig("timeout", std::optional<std::string>("30"));
    auto result = obj.getConfig("missing_key");
    EXPECT_FALSE(result.has_value());
}

TEST(GetconfigTest, EdgeCase_EmptyKey) {
    modern::OptionalDemo obj;
    obj.setConfig("", std::optional<std::string>("empty_key_value"));
    auto result = obj.getConfig("");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(*result, "empty_key_value");
}

TEST(GetconfigTest, EdgeCase_NoConfigsSet) {
    modern::OptionalDemo obj;
    auto result = obj.getConfig("any_key");
    EXPECT_FALSE(result.has_value());
}

TEST(GetconfigTest, MultipleConfigs_Retrieval) {
    modern::OptionalDemo obj;
    obj.setConfig("host", std::optional<std::string>("localhost"));
    obj.setConfig("port", std::optional<std::string>("8080"));
    
    auto host_result = obj.getConfig("host");
    auto port_result = obj.getConfig("port");
    
    EXPECT_TRUE(host_result.has_value());
    EXPECT_EQ(*host_result, "localhost");
    EXPECT_TRUE(port_result.has_value());
    EXPECT_EQ(*port_result, "8080");
}

// ========== Tests for: getValues ==========
TEST(GetvaluesTest, ReturnsEmptyVectorByDefault) {
    modern::TypeDeduction obj;
    const auto& result = obj.getValues();
    EXPECT_TRUE(result.empty());
}

TEST(GetvaluesTest, ReturnsReferenceToInternalVector) {
    modern::TypeDeduction obj;
    obj.addValue(42);
    const auto& result = obj.getValues();
    EXPECT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0], 42);
}

TEST(GetvaluesTest, ReturnsSameReferenceOnMultipleCalls) {
    modern::TypeDeduction obj;
    obj.addValue(1);
    const auto& result1 = obj.getValues();
    obj.addValue(2);
    const auto& result2 = obj.getValues();
    EXPECT_EQ(&result1, &result2);
}

// ========== Tests for: process ==========
TEST(ProcessTest, NormalCase) {
    modern::Derived obj;
    obj.process();
}

// ========== Tests for: calculate ==========
TEST(CalculateTest, NormalCase) {
    modern::Derived obj;
    EXPECT_EQ(obj.calculate(5), 10);
}

TEST(CalculateTest, ZeroInput) {
    modern::Derived obj;
    EXPECT_EQ(obj.calculate(0), 0);
}

TEST(CalculateTest, NegativeInput) {
    modern::Derived obj;
    EXPECT_EQ(obj.calculate(-3), -6);
}

TEST(CalculateTest, LargePositiveInput) {
    modern::Derived obj;
    EXPECT_EQ(obj.calculate(1000000), 2000000);
}

TEST(CalculateTest, LargeNegativeInput) {
    modern::Derived obj;
    EXPECT_EQ(obj.calculate(-1000000), -2000000);
}

// ========== Tests for: getValuesCopy ==========
TEST(GetvaluescopyTest, ReturnsCopyOfEmptyVector) {
    modern::TypeDeduction obj;
    auto result = obj.getValuesCopy();
    EXPECT_TRUE(result.empty());
}

TEST(GetvaluescopyTest, ReturnsCopyAfterAddingValues) {
    modern::TypeDeduction obj;
    obj.addValue(10);
    obj.addValue(20);
    obj.addValue(30);
    auto result = obj.getValuesCopy();
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 10);
    EXPECT_EQ(result[1], 20);
    EXPECT_EQ(result[2], 30);
}

TEST(GetvaluescopyTest, IndependentFromOriginalVector) {
    modern::TypeDeduction obj;
    obj.addValue(5);
    auto copy = obj.getValuesCopy();
    copy[0] = 100;
    // Original should remain unchanged
    auto original = obj.getValues();
    EXPECT_EQ(original[0], 5);
}

// ========== Tests for: process ==========
TEST(ProcessTest, NormalCase) {
    modern::FinalClass obj;
    obj.process();
}

// ========== Tests for: increment ==========
TEST(IncrementTest, NormalCase) {
    modern::Counter obj;
    int initial_value = obj.value();
    obj.increment();
    EXPECT_EQ(obj.value(), initial_value + 1);
}

TEST(IncrementTest, MultipleIncrements) {
    modern::Counter obj;
    obj.increment();
    obj.increment();
    obj.increment();
    EXPECT_EQ(obj.value(), 3);
}

TEST(IncrementTest, TotalIncrementsIncreases) {
    modern::Counter obj;
    int initial_total = modern::Counter::totalIncrements();
    obj.increment();
    EXPECT_EQ(modern::Counter::totalIncrements(), initial_total + 1);
}

TEST(IncrementTest, NamedCounterIncrement) {
    modern::Counter obj("test_counter");
    int initial_value = obj.value();
    obj.increment();
    EXPECT_EQ(obj.value(), initial_value + 1);
    EXPECT_EQ(obj.name(), "test_counter");
}

TEST(IncrementTest, GlobalStatsReset) {
    modern::Counter::resetGlobalStats();
    modern::Counter obj;
    obj.increment();
    obj.increment();
    EXPECT_EQ(obj.value(), 2);
    EXPECT_EQ(modern::Counter::totalIncrements(), 2);
}

TEST(IncrementTest, MaxValueNotIncremented) {
    modern::Counter obj;
    modern::Counter::resetGlobalStats();
    // Increment until near MAX_VALUE (assuming MAX_VALUE is 1000000 based on typical implementation)
    for (int i = 0; i < 999999; ++i) {
        obj.increment();
    }
    int initial_value = obj.value();
    int initial_total = modern::Counter::totalIncrements();
    
    // Next increment should reach MAX_VALUE
    obj.increment();
    EXPECT_EQ(obj.value(), 1000000);
    EXPECT_EQ(modern::Counter::totalIncrements(), initial_total + 1);
    
    // Next increment should NOT change value_ since it would exceed MAX_VALUE
    obj.increment();
    EXPECT_EQ(obj.value(), 1000000);
    EXPECT_EQ(modern::Counter::totalIncrements(), initial_total + 1);
}

// ========== Tests for: getEnvVar ==========
#include <cstdlib>  // For std::getenv, std::putenv
#include <unistd.h> // For environ (POSIX)

TEST(GetenvvarTest, NormalCase) {
    // Use setenv from C library (not std::setenv)
    setenv("TEST_VAR", "test_value", 1);
    auto result = modern::OptionalDemo::getEnvVar("TEST_VAR");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(*result, "test_value");
}

TEST(GetenvvarTest, NonExistentVar) {
    auto result = modern::OptionalDemo::getEnvVar("NON_EXISTENT_VAR_12345");
    EXPECT_FALSE(result.has_value());
}

TEST(GetenvvarTest, EmptyName) {
    auto result = modern::OptionalDemo::getEnvVar("");
    EXPECT_FALSE(result.has_value());
}

TEST(GetenvvarTest, VarWithEmptyValue) {
    setenv("EMPTY_VAR", "", 1);
    auto result = modern::OptionalDemo::getEnvVar("EMPTY_VAR");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(*result, "");
}

TEST(GetenvvarTest, SpecialCharsInValue) {
    setenv("SPECIAL_VAR", "hello\nworld\t!", 1);
    auto result = modern::OptionalDemo::getEnvVar("SPECIAL_VAR");
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(*result, "hello\nworld\t!");
}
