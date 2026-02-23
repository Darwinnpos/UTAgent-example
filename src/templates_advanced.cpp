/**
 * templates_advanced.cpp - 高级模板实现
 *
 * 注意：大多数模板实现在头文件中，这里只放特化实现
 */

#include "templates_advanced.h"
#include <map>

namespace tmpl {

// ============== 函数模板特化实现 ==============

template<>
std::string toString<bool>(const bool& value) {
    return value ? "true" : "false";
}

template<>
std::string toString<const char*>(const char* const& value) {
    return value ? std::string(value) : "null";
}

// ============== 显式实例化 (可选，帮助链接) ==============

// 显式实例化常用类型
template class FixedArray<int, 10>;
template class FixedArray<double, 10>;
template class FixedArray<std::string, 10>;

template class Stack<int>;
template class Stack<double>;
template class Stack<std::string>;

template class Wrapper<int>;
template class Wrapper<double>;
template class Wrapper<std::string>;

// 显式实例化函数模板
template int maxValue<int>(int, int);
template double maxValue<double>(double, double);

template int minValue<int>(int, int);
template double minValue<double>(double, double);

template void swap<int>(int&, int&);
template void swap<double>(double&, double&);

template int sum<int>(int);
template int sum<int, int>(int, int);
template int sum<int, int, int>(int, int, int);

template double sum<double>(double);
template double sum<double, double>(double, double);

}  // namespace tmpl
