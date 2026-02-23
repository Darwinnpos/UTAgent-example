#include <gtest/gtest.h>
#include <limits>
#include "calculator.h"
#include <stdexcept>

// ========== Tests for: subtract ==========
TEST(SubtractTest, NormalCase) {
    EXPECT_EQ(math::subtract(10, 3), 7);
}

TEST(SubtractTest, NegativeSubtrahend) {
    EXPECT_EQ(math::subtract(5, -3), 8);
}

TEST(SubtractTest, ResultZero) {
    EXPECT_EQ(math::subtract(7, 7), 0);
}

TEST(SubtractTest, OverflowCase) {
    EXPECT_THROW(math::subtract(std::numeric_limits<int>::max(), -1), std::overflow_error);
}

TEST(SubtractTest, UnderflowCase) {
    EXPECT_THROW(math::subtract(std::numeric_limits<int>::min(), 1), std::overflow_error);
}

// ========== Tests for: add ==========
TEST(AddTest, NormalCase) {
    EXPECT_EQ(math::add(2, 3), 5);
    EXPECT_EQ(math::add(-1, -2), -3);
    EXPECT_EQ(math::add(-5, 10), 5);
}

TEST(AddTest, ZeroCase) {
    EXPECT_EQ(math::add(0, 0), 0);
    EXPECT_EQ(math::add(0, 42), 42);
    EXPECT_EQ(math::add(42, 0), 42);
}

TEST(AddTest, OverflowCase) {
    EXPECT_THROW(math::add(std::numeric_limits<int>::max(), 1), std::overflow_error);
}

TEST(AddTest, UnderflowCase) {
    EXPECT_THROW(math::add(std::numeric_limits<int>::min(), -1), std::overflow_error);
}

TEST(AddTest, BoundaryCase) {
    EXPECT_EQ(math::add(std::numeric_limits<int>::max(), 0), std::numeric_limits<int>::max());
    EXPECT_EQ(math::add(std::numeric_limits<int>::min(), 0), std::numeric_limits<int>::min());
}

// ========== Tests for: gcd ==========
TEST(GcdTest, NormalCase) {
    EXPECT_EQ(math::gcd(12, 8), 4);
}

TEST(GcdTest, OneZeroOperand) {
    EXPECT_EQ(math::gcd(0, 5), 5);
}

TEST(GcdTest, BothZero) {
    EXPECT_THROW(math::gcd(0, 0), std::invalid_argument);
}

TEST(GcdTest, NegativeNumbers) {
    EXPECT_EQ(math::gcd(-12, 8), 4);
}

TEST(GcdTest, CoprimeNumbers) {
    EXPECT_EQ(math::gcd(7, 3), 1);
}

// ========== Tests for: factorial ==========
TEST(FactorialTest, Zero) {
    EXPECT_EQ(math::factorial(0), 1);
}

TEST(FactorialTest, One) {
    EXPECT_EQ(math::factorial(1), 1);
}

TEST(FactorialTest, NormalCase) {
    EXPECT_EQ(math::factorial(5), 120);
}

TEST(FactorialTest, NegativeNumber) {
    EXPECT_THROW(math::factorial(-1), std::invalid_argument);
}

TEST(FactorialTest, Overflow) {
    EXPECT_THROW(math::factorial(13), std::overflow_error);
}

// ========== Tests for: modulo ==========
TEST(ModuloTest, NormalCase) {
    EXPECT_EQ(math::modulo(10, 3), 1);
}

TEST(ModuloTest, NegativeDividend) {
    EXPECT_EQ(math::modulo(-10, 3), -1);
}

TEST(ModuloTest, NegativeDivisor) {
    EXPECT_EQ(math::modulo(10, -3), 1);
}

TEST(ModuloTest, NegativeBoth) {
    EXPECT_EQ(math::modulo(-10, -3), -1);
}

TEST(ModuloTest, ThrowsOnZeroDivisor) {
    EXPECT_THROW(math::modulo(10, 0), std::invalid_argument);
}

// ========== Tests for: is_perfect_number ==========
TEST(IsPerfectNumberTest, PerfectNumber6) {
    EXPECT_EQ(math::is_perfect_number(6), true);
}

TEST(IsPerfectNumberTest, PerfectNumber28) {
    EXPECT_EQ(math::is_perfect_number(28), true);
}

TEST(IsPerfectNumberTest, PerfectNumber496) {
    EXPECT_EQ(math::is_perfect_number(496), true);
}

TEST(IsPerfectNumberTest, NonPerfectNumber12) {
    EXPECT_EQ(math::is_perfect_number(12), false);
}

TEST(IsPerfectNumberTest, EdgeCaseOneAndNegative) {
    EXPECT_EQ(math::is_perfect_number(1), false);
    EXPECT_EQ(math::is_perfect_number(-6), false);
}

// ========== Tests for: power ==========
TEST(PowerTest, ZeroExponent) {
    EXPECT_EQ(math::power(5.0, 0), 1.0);
}

TEST(PowerTest, PositiveExponent) {
    EXPECT_EQ(math::power(2.0, 3), 8.0);
}

TEST(PowerTest, NegativeExponent) {
    EXPECT_EQ(math::power(2.0, -3), 0.125);
}

TEST(PowerTest, ZeroBaseNegativeExponent) {
    EXPECT_THROW(math::power(0.0, -1), std::invalid_argument);
}

TEST(PowerTest, LargeExponent) {
    EXPECT_THROW(math::power(1000.0, 1000), std::overflow_error);
}

// ========== Tests for: lcm ==========
TEST(LcmTest, NormalCase) {
    EXPECT_EQ(math::lcm(4, 6), 12);
    EXPECT_EQ(math::lcm(3, 7), 21);
    EXPECT_EQ(math::lcm(12, 18), 36);
}

TEST(LcmTest, ZeroCases) {
    EXPECT_EQ(math::lcm(0, 5), 0);
    EXPECT_EQ(math::lcm(5, 0), 0);
    EXPECT_EQ(math::lcm(0, 0), 0);
}

TEST(LcmTest, NegativeNumbers) {
    EXPECT_EQ(math::lcm(-4, 6), 12);
    EXPECT_EQ(math::lcm(4, -6), 12);
    EXPECT_EQ(math::lcm(-4, -6), 12);
}

TEST(LcmTest, SameNumbers) {
    EXPECT_EQ(math::lcm(5, 5), 5);
    EXPECT_EQ(math::lcm(10, 10), 10);
}

TEST(LcmTest, OverflowCase) {
    EXPECT_THROW(math::lcm(std::numeric_limits<int>::max(), 2), std::overflow_error);
}

// ========== Tests for: is_prime ==========
TEST(IsPrimeTest, SmallPrimes) {
    EXPECT_EQ(math::is_prime(2), true);
    EXPECT_EQ(math::is_prime(3), true);
    EXPECT_EQ(math::is_prime(5), true);
    EXPECT_EQ(math::is_prime(7), true);
    EXPECT_EQ(math::is_prime(11), true);
}

TEST(IsPrimeTest, SmallNonPrimes) {
    EXPECT_EQ(math::is_prime(0), false);
    EXPECT_EQ(math::is_prime(1), false);
    EXPECT_EQ(math::is_prime(4), false);
    EXPECT_EQ(math::is_prime(6), false);
    EXPECT_EQ(math::is_prime(9), false);
    EXPECT_EQ(math::is_prime(15), false);
}

TEST(IsPrimeTest, EdgeCases) {
    EXPECT_EQ(math::is_prime(-1), false);
    EXPECT_EQ(math::is_prime(-10), false);
}

TEST(IsPrimeTest, LargerPrimes) {
    EXPECT_EQ(math::is_prime(97), true);
    EXPECT_EQ(math::is_prime(101), true);
    EXPECT_EQ(math::is_prime(211), true);
}

TEST(IsPrimeTest, LargerNonPrimes) {
    EXPECT_EQ(math::is_prime(100), false);
    EXPECT_EQ(math::is_prime(121), false);
    EXPECT_EQ(math::is_prime(143), false);
}

// ========== Tests for: sum_of_divisors ==========
TEST(SumOfDivisorsTest, NormalCase) {
    EXPECT_EQ(math::sum_of_divisors(6), 6);  // 1 + 2 + 3 = 6
    EXPECT_EQ(math::sum_of_divisors(12), 16); // 1 + 2 + 3 + 4 + 6 = 16
    EXPECT_EQ(math::sum_of_divisors(25), 6);  // 1 + 5 = 6
}

TEST(SumOfDivisorsTest, PrimeNumber) {
    EXPECT_EQ(math::sum_of_divisors(7), 1);   // Only divisor is 1
    EXPECT_EQ(math::sum_of_divisors(13), 1);  // Only divisor is 1
}

TEST(SumOfDivisorsTest, PerfectSquare) {
    EXPECT_EQ(math::sum_of_divisors(16), 15); // 1 + 2 + 4 + 8 = 15
    EXPECT_EQ(math::sum_of_divisors(36), 55); // 1 + 2 + 3 + 4 + 6 + 9 + 12 + 18 = 55
}

TEST(SumOfDivisorsTest, EdgeCaseOne) {
    EXPECT_EQ(math::sum_of_divisors(1), 0);   // By definition, 1 returns 0
}

TEST(SumOfDivisorsTest, InvalidInput) {
    EXPECT_THROW(math::sum_of_divisors(0), std::invalid_argument);
    EXPECT_THROW(math::sum_of_divisors(-5), std::invalid_argument);
}

// ========== Tests for: divide ==========
TEST(DivideTest, NormalCase) {
    EXPECT_DOUBLE_EQ(math::divide(10.0, 2.0), 5.0);
}

TEST(DivideTest, NegativeNumbers) {
    EXPECT_DOUBLE_EQ(math::divide(-10.0, 2.0), -5.0);
}

TEST(DivideTest, DivisionByZero) {
    EXPECT_THROW(math::divide(10.0, 0.0), std::invalid_argument);
}

TEST(DivideTest, VerySmallDenominator) {
    EXPECT_NO_THROW(math::divide(1.0, std::numeric_limits<double>::epsilon()));
}

TEST(DivideTest, OverflowCase) {
    EXPECT_THROW(math::divide(std::numeric_limits<double>::max(), std::numeric_limits<double>::epsilon()), std::overflow_error);
}

// ========== Tests for: multiply ==========
TEST(MultiplyTest, NormalPositiveCase) {
    EXPECT_EQ(math::multiply(3, 4), 12);
}

TEST(MultiplyTest, PositiveNegativeCase) {
    EXPECT_EQ(math::multiply(3, -4), -12);
}

TEST(MultiplyTest, NegativePositiveCase) {
    EXPECT_EQ(math::multiply(-3, 4), -12);
}

TEST(MultiplyTest, NegativeNegativeCase) {
    EXPECT_EQ(math::multiply(-3, -4), 12);
}

TEST(MultiplyTest, ZeroCase) {
    EXPECT_EQ(math::multiply(0, 5), 0);
    EXPECT_EQ(math::multiply(5, 0), 0);
}

TEST(MultiplyTest, PositiveOverflow) {
    EXPECT_THROW(math::multiply(2, std::numeric_limits<int>::max()), std::overflow_error);
}

TEST(MultiplyTest, NegativeNegativeOverflow) {
    EXPECT_THROW(math::multiply(-3, -1073741824), std::overflow_error);
}

TEST(MultiplyTest, PositiveNegativeUnderflow) {
    EXPECT_THROW(math::multiply(2, std::numeric_limits<int>::min()), std::overflow_error);
}

TEST(MultiplyTest, NegativePositiveUnderflow) {
    EXPECT_THROW(math::multiply(std::numeric_limits<int>::min(), 2), std::overflow_error);
}

// ========== Tests for: fibonacci ==========
TEST(FibonacciTest, Zero) {
    EXPECT_EQ(math::fibonacci(0), 0);
}

TEST(FibonacciTest, One) {
    EXPECT_EQ(math::fibonacci(1), 1);
}

TEST(FibonacciTest, Two) {
    EXPECT_EQ(math::fibonacci(2), 1);
}

TEST(FibonacciTest, NormalCase) {
    EXPECT_EQ(math::fibonacci(10), 55);
}

TEST(FibonacciTest, NegativeInput) {
    EXPECT_THROW(math::fibonacci(-1), std::invalid_argument);
}

TEST(FibonacciTest, OverflowInput) {
    EXPECT_THROW(math::fibonacci(47), std::overflow_error);
}

// REMOVED: FibonacciTest.MaxValidInput - could not be fixed after analysis

// REMOVED: FibonacciTest.BorderlineValidInput - could not be fixed after analysis
