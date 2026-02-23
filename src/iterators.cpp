/**
 * iterators.cpp - 迭代器模块实现
 *
 * 注意：大多数模板实现在头文件中
 */

#include "iterators.h"

namespace iter {

// 显式实例化常用类型
template class SimpleList<int>;
template class SimpleList<double>;
template class SimpleList<std::string>;

template class DynamicArray<int>;
template class DynamicArray<double>;
template class DynamicArray<std::string>;

template class Dictionary<std::string, int>;
template class Dictionary<std::string, std::string>;
template class Dictionary<int, std::string>;

template class HashMap<std::string, int>;
template class HashMap<std::string, std::string>;
template class HashMap<int, std::string>;

}  // namespace iter
