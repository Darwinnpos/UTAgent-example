/**
 * calculator.h - 基础数学运算
 */

#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stdexcept>

namespace math {

int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
double divide(double a, double b);
int modulo(int a, int b);
double power(double base, int exponent);
int factorial(int n);
int gcd(int a, int b);
int lcm(int a, int b);
bool is_prime(int n);

// 高级数学函数
double sqrt_newton(double x, double epsilon = 1e-10);
int fibonacci(int n);
bool is_perfect_number(int n);
int sum_of_divisors(int n);

}  // namespace math

#endif  // CALCULATOR_H
