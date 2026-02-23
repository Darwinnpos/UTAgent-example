# UTAgent 场景覆盖分析

本文档分析 example 中 C++ 代码涵盖的各种**代码结构和语法特性**，确保 UTAgent 能在所有场景下正常生成单元测试。

---

## 1. 函数特性场景

### 1.1 参数类型

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 基本类型参数 | `add(int a, int b)` | int, double 等 |
| const引用参数 | `ArrayStats(const std::vector<T>& data)` | 避免拷贝 |
| 非const引用参数 | `int& operator[](size_t index)` | 可修改 |
| 指针参数 | `setDepartment(Department* dept)` | 裸指针 |
| 智能指针参数 | `addShape(std::shared_ptr<Shape> shape)` | shared_ptr |
| unique_ptr参数 | `addDepartment(std::unique_ptr<Department>)` | 所有权转移 |
| 函数对象参数 | `filterBy(arr, std::function<bool(int)>)` | lambda/函数指针 |
| 初始化列表 | `IntArray(std::initializer_list<int>)` | 花括号初始化 |

### 1.2 返回类型

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 基本类型返回 | `int add(int, int)` | 值返回 |
| void返回 | `void push_back(int)` | 无返回值 |
| bool返回 | `bool is_prime(int)` | 布尔判断 |
| 对象返回 | `IntArray sorted() const` | 返回新对象 |
| 引用返回 | `int& operator[]` | 返回引用 |
| const引用返回 | `const std::vector<int>& toVector()` | 常量引用 |
| 指针返回 | `Department* getDepartment()` | 裸指针 |
| 智能指针返回 | `std::shared_ptr<Employee> findEmployee()` | shared_ptr |
| std::string返回 | `std::string toUpper(str)` | 字符串 |
| std::vector返回 | `std::vector<int> sortAscending()` | 容器 |
| 链式调用返回 | `StringBuilder& append()` | 返回*this |

### 1.3 函数重载

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 参数类型重载 | `isInRange(int)` vs `isInRange(double)` | 同名不同参数类型 |
| 参数个数重载 | `split(str, char)` vs `split(str, string)` | 不同分隔符类型 |
| const重载 | `operator[]` const vs 非const | 常量/非常量版本 |
| 多重载组合 | `append(string)`, `append(char)`, `append(int)` | 3种重载 |

### 1.4 默认参数

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 单默认参数 | `sqrt_newton(x, epsilon = 1e-10)` | 精度默认值 |
| 字符默认值 | `padLeft(str, width, fill = ' ')` | 字符默认空格 |
| 字符串默认值 | `formatCurrency(value, symbol = "$")` | 字符串默认值 |
| 多默认参数 | `fromDouble(value, precision = 6)` | 精度默认值 |

### 1.5 函数限定符

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| const成员函数 | `int sum() const` | 不修改对象状态 |
| 非const成员函数 | `void push_back(int)` | 修改对象状态 |
| static函数 | `compute_exp_taylor` (文件内static) | 内部链接 |
| 虚函数 | `virtual double area() const` | 可被覆盖 |
| 纯虚函数 | `virtual double area() const = 0` | 必须覆盖 |
| override | `double area() const override` | 显式覆盖 |
| = default | `~ArrayOperations() = default` | 默认实现 |
| = delete | (未使用但应支持) | 禁用函数 |

---

## 2. 类结构场景

### 2.1 继承关系

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 单继承 | `Circle : public Shape` | 单一基类 |
| 多层继承 | `Executive : Manager : Employee : Person` | 继承链 |
| 多重继承 | `DrawableCircle : Circle, IDrawable, ITransformable` | 多基类 |
| 接口继承 | `class IDrawable { virtual void draw() = 0; }` | 纯虚接口 |
| protected继承成员 | `Rectangle::width_` 被 `Square` 访问 | 受保护成员 |

### 2.2 抽象类与接口

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 抽象基类 | `Shape` (含纯虚函数) | 不可实例化 |
| 纯接口 | `IDrawable`, `ITransformable` | 全纯虚函数 |
| 部分抽象 | `Shape` 有 `describe()` 默认实现 | 混合抽象 |
| 虚析构函数 | `virtual ~Shape() = default` | 正确析构 |

### 2.3 组合与聚合

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 值组合 | `Circle` 包含 `Point center_` | 值成员 |
| 指针聚合 | `Manager` 包含 `vector<Employee*>` | 裸指针容器 |
| shared_ptr聚合 | `ShapeContainer` 包含 `vector<shared_ptr<Shape>>` | 共享所有权 |
| unique_ptr组合 | `Company` 包含 `vector<unique_ptr<Department>>` | 独占所有权 |
| 弱引用关联 | `Employee::department_` 指向 `Department*` | 不拥有 |

### 2.4 构造函数

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 默认构造 | `IntArray() = default` | 无参数 |
| 带参构造 | `Circle(Point center, double radius)` | 多参数 |
| 初始化列表构造 | `IntArray(std::initializer_list<int>)` | 花括号初始化 |
| explicit构造 | `explicit ArrayStats(const vector<T>&)` | 禁止隐式转换 |
| 初始化列表 | `: center_(center), radius_(radius)` | 成员初始化列表 |
| 委托构造 | (未使用但应支持) | 调用其他构造函数 |
| 继承构造链 | `Manager : Employee(name, age, ...)` | 调用基类构造 |

### 2.5 析构函数

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 默认析构 | `~StringUtils() = default` | 默认实现 |
| 虚析构 | `virtual ~Shape() = default` | 多态基类 |
| 自定义析构 | (未使用但应支持) | 资源释放 |

---

## 3. 模板场景

### 3.1 类模板

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 模板类定义 | `template<typename T> class ArrayStats` | 泛型类 |
| 模板成员函数 | `T ArrayStats<T>::findMax() const` | 模板方法 |
| 模板实例化 | `ArrayStats<int>`, `ArrayStats<double>` | 具体类型 |
| 模板in-header实现 | `ArrayStats` 全在头文件 | 模板必须可见 |

### 3.2 函数模板

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 模板函数 | `Repository<T>::findAll()` | 泛型函数 |
| lambda内模板 | `fibonacci` 内的矩阵操作lambda | 内联泛型 |

---

## 4. 运算符重载

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 下标运算符[] | `IntArray::operator[]` | 索引访问 |
| const版本[] | `const int& operator[](size_t) const` | 常量访问 |
| 非const版本[] | `int& operator[](size_t)` | 可修改访问 |
| (未覆盖但应支持) | `operator+`, `operator==` 等 | 算术/比较 |

---

## 5. 异常处理场景

### 5.1 异常类型

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| std::invalid_argument | `divide` 除零 | 参数无效 |
| std::out_of_range | `IntArray::at()` 越界 | 索引越界 |
| std::overflow_error | `add` 整数溢出 | 数值溢出 |
| std::underflow_error | (未使用) | 数值下溢 |
| std::runtime_error | `sqrt_newton` 不收敛 | 运行时错误 |

### 5.2 异常触发条件

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 空输入 | `StringConverter::toInt("")` | 空字符串 |
| 空容器 | `ArrayStats::findMax()` 空数组 | 空容器操作 |
| 除零 | `divide(x, 0)` | 除数为零 |
| 溢出 | `add(INT_MAX, 1)` | 数值溢出 |
| 索引越界 | `at(size)` | 越界访问 |
| 非法参数 | `factorial(-1)` | 负数阶乘 |
| 格式错误 | `hexToInt("GG")` | 无效格式 |

---

## 6. STL容器使用场景

### 6.1 容器类型

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| std::vector | 几乎所有模块 | 动态数组 |
| std::string | 字符串处理 | 字符串 |
| std::set | `ChineseValidator::validProvinces` | 有序集合 |
| std::unordered_set | `PasswordValidator::uniqueChars` | 哈希集合 |
| std::map | (未使用) | 有序映射 |
| std::unordered_map | (未使用) | 哈希映射 |

### 6.2 STL算法

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| std::sort | `sortAscending` | 排序 |
| std::find | `IntArray::find` | 查找 |
| std::count | `countOccurrences` | 计数 |
| std::transform | `toUpper` | 变换 |
| std::accumulate | `ArrayStats::sum` | 累加 |
| std::max_element | `findMax` | 最大值 |
| std::min_element | `findMin` | 最小值 |
| std::unique | `removeDuplicates` | 去重 |
| std::reverse | `reverse` | 反转 |
| std::remove_if | `removeSubordinate` | 条件删除 |

---

## 7. 特殊语法场景

### 7.1 Lambda表达式

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 简单lambda | `filterBy(arr, [](int x){return x>0;})` | 谓词 |
| 捕获外部变量 | `[&](Employee* e)` | 引用捕获 |
| 内联定义 | `fibonacci`内的矩阵lambda | 复杂lambda |
| std::function参数 | `filterBy(arr, std::function<bool(int)>)` | 泛型回调 |

### 7.2 类型转换

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| static_cast | `static_cast<int>(result)` | 显式转换 |
| 隐式转换 | `double avg = sum / size` | 自动转换 |
| (未使用) | dynamic_cast, reinterpret_cast | 其他转换 |

### 7.3 命名空间

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 自定义命名空间 | `namespace math`, `namespace array` | 命名空间定义 |
| 嵌套命名空间 | (未使用) | namespace a::b |
| using声明 | (未使用) | using namespace |

---

## 8. 数值处理场景

### 8.1 边界值处理

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| INT_MAX/INT_MIN | `add`, `subtract`, `multiply` | 整数边界 |
| DBL_MAX/DBL_MIN | `divide` 溢出检查 | 浮点边界 |
| DBL_EPSILON | `divide` 除零判断 | 浮点精度 |
| 无穷大处理 | `sqrt_newton(INFINITY)` | infinity |
| NaN处理 | `sqrt_newton(NAN)` | not a number |

### 8.2 精度控制

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 浮点比较 | `Triangle::isEquilateral` 用epsilon | 精度容差 |
| 高精度计算 | `compute_exp_taylor` | Kahan求和 |
| 收敛判断 | `sqrt_newton` 相对误差 | 迭代精度 |

---

## 9. 访问控制场景

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| public成员 | 大多数接口函数 | 公开访问 |
| private成员 | `data_`, `buffer_` 等 | 私有数据 |
| protected成员 | `Rectangle::width_`, `Shape::valid_` | 子类可访问 |
| friend | (未使用) | 友元 |

---

## 10. 依赖关系场景

### 10.1 头文件依赖

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 标准库依赖 | `<vector>`, `<string>`, `<algorithm>` | STL |
| 自定义头文件依赖 | `array_utils.cpp` include `calculator.h` | 跨模块 |
| 前向声明 | `class Department;` in organization.h | 解决循环 |

### 10.2 函数调用依赖

| 场景 | 示例代码位置 | 说明 |
|------|------------|------|
| 跨模块函数调用 | `getPrimesInRange` 调用 `math::is_prime` | 需要stub |
| 类内部方法调用 | `isValid` 调用 `strength` | 内部依赖 |
| 递归调用 | `factorial`, `power` (负指数) | 递归函数 |
| 链式调用 | `StringBuilder::append().append()` | 方法链 |

---

## 11. 关键场景优先级

### P0 - 必须支持

1. **基础函数**：简单参数、简单返回值
2. **异常处理**：能识别并测试异常路径
3. **空/边界输入**：空容器、空字符串、边界值
4. **const正确性**：const成员函数测试

### P1 - 应该支持

1. **类继承**：单继承、多层继承
2. **虚函数/多态**：基类指针调用派生类方法
3. **模板类**：至少支持常见实例化
4. **智能指针**：shared_ptr、unique_ptr参数

### P2 - 尽量支持

1. **多重继承**：多个基类
2. **复杂lambda**：捕获变量的lambda
3. **运算符重载**：operator[]等
4. **函数重载**：同名不同签名

### P3 - 可选支持

1. **模板元编程**：(当前代码未涉及)
2. **SFINAE**：(当前代码未涉及)
3. **变参模板**：(当前代码未涉及)

---

## 12. UTAgent 测试矩阵

| 代码特性 | calculator | array_utils | string_utils | shape | organization | converter | validator |
|---------|------------|-------------|--------------|-------|--------------|-----------|-----------|
| 简单函数 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| 函数重载 | | ✓ | ✓ | | | ✓ | ✓ |
| 默认参数 | ✓ | | ✓ | | | ✓ | |
| 模板类 | | ✓ | | | ✓ | | |
| 单继承 | | | | ✓ | ✓ | | |
| 多层继承 | | | | ✓ | ✓ | | |
| 多重继承 | | | | ✓ | | | |
| 抽象类 | | | | ✓ | ✓ | | |
| 纯虚函数 | | | | ✓ | ✓ | | |
| 运算符重载 | | ✓ | | | | | |
| 异常处理 | ✓ | ✓ | ✓ | | | ✓ | |
| 智能指针 | | | | ✓ | ✓ | | |
| lambda | | ✓ | | | ✓ | | ✓ |
| STL容器 | ✓ | ✓ | ✓ | ✓ | ✓ | | ✓ |
| 跨模块依赖 | | ✓ | | | | ✓ | ✓ |
| 组合关系 | | | | ✓ | ✓ | ✓ | ✓ |
| 聚合关系 | | | | ✓ | ✓ | | |
| 链式调用 | | | ✓ | | | | |

---

---

# 第二部分：缺失场景分析

以下是当前 example 代码**未覆盖**但实际项目中常见的场景，UTAgent 需要支持这些场景才能在生产环境中正常工作。

---

## 14. 缺失的函数特性

### 14.1 移动语义 (C++11) ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 右值引用参数 `T&&` | `void push(std::string&& s)` | 现代C++核心特性 |
| std::move使用 | `vec.push_back(std::move(item))` | 性能优化常用 |
| 移动构造函数 | `Class(Class&& other) noexcept` | Rule of 5 |
| 移动赋值运算符 | `Class& operator=(Class&&) noexcept` | Rule of 5 |
| 完美转发 | `template<typename T> void f(T&& arg)` | 泛型库必需 |

### 14.2 拷贝控制 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 拷贝构造函数 | `Class(const Class& other)` | 深拷贝需要 |
| 拷贝赋值运算符 | `Class& operator=(const Class&)` | 赋值语义 |
| Rule of 5完整实现 | 5个特殊成员函数 | 资源管理类必需 |
| = delete禁用拷贝 | `Class(const Class&) = delete` | 禁止拷贝 |

### 14.3 现代C++关键字 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| noexcept | `void func() noexcept` | 异常规范 |
| constexpr函数 | `constexpr int factorial(int n)` | 编译期计算 |
| constexpr变量 | `constexpr double PI = 3.14159` | 编译期常量 |
| auto返回类型 | `auto func() -> int` | 尾置返回类型 |
| decltype | `decltype(expr)` | 类型推导 |
| final类/方法 | `class Derived final` | 禁止继承 |

### 14.4 静态成员 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 静态成员函数 | `static int getInstance()` | 工厂模式常用 |
| 静态成员变量 | `static int count_` | 单例/计数器 |
| 静态常量 | `static const int MAX = 100` | 类级别常量 |
| 静态inline变量(C++17) | `static inline int x = 0` | 头文件定义 |

### 14.5 函数指针与回调

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| C风格函数指针 | `void (*callback)(int)` | C库交互 |
| 成员函数指针 | `void (Class::*mfp)()` | 反射/回调 |
| 带捕获的lambda转函数指针 | 不可直接转换 | 需要std::function |

---

## 15. 缺失的类特性

### 15.1 特殊类类型 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| struct关键字 | `struct Point { int x, y; }` | C兼容/POD |
| 嵌套类 | `class Outer { class Inner {}; }` | 实现隐藏 |
| 局部类 | 函数内定义的类 | 罕见但存在 |
| 匿名struct/union | `struct { int x; } point;` | C风格代码 |
| union | `union Value { int i; float f; }` | 类型双关 |

### 15.2 enum类型 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| enum class | `enum class Color { Red, Green }` | 强类型枚举 |
| 传统enum | `enum Status { OK, ERROR }` | C风格枚举 |
| enum作为参数 | `void setColor(Color c)` | 枚举参数 |
| enum作为返回值 | `Status getStatus()` | 枚举返回 |
| enum位标志 | `enum Flags { A=1, B=2, C=4 }` | 位运算 |

### 15.3 友元 ⚠️ 中等缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 友元函数 | `friend bool operator==(A, B)` | 运算符重载常用 |
| 友元类 | `friend class Factory` | 工厂模式 |
| 友元成员函数 | `friend void B::access()` | 精确控制 |

### 15.4 mutable关键字

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| mutable成员 | `mutable int cache_` | const方法可修改 |
| mutable lambda | `[x]() mutable { x++; }` | lambda可修改捕获 |

---

## 16. 缺失的运算符重载 ⚠️ 重要缺失

| 缺失场景 | 说明 | 常见用途 |
|---------|------|---------|
| operator== / != | 相等比较 | 容器/算法要求 |
| operator< / > / <= / >= | 排序比较 | std::sort等 |
| operator<=> (C++20) | 三路比较 | 自动生成比较 |
| operator+ / - / * / / | 算术运算 | 数学类 |
| operator+= / -= 等 | 复合赋值 | 配合算术 |
| operator++ / -- | 递增递减 | 迭代器 |
| operator<< / >> | 流运算 | 日志输出 |
| operator() | 函数调用 | 仿函数 |
| operator* / -> | 解引用 | 智能指针 |
| operator bool | 布尔转换 | 条件判断 |
| operator T() | 类型转换 | 隐式转换 |

---

## 17. 缺失的模板特性 ⚠️ 重要缺失

### 17.1 函数模板

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 独立函数模板 | `template<typename T> T max(T a, T b)` | 泛型函数 |
| 模板参数推导 | `max(1, 2)` 自动推导T | 使用便利性 |
| 显式实例化 | `template int max<int>(int, int)` | 链接控制 |

### 17.2 模板特化

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 全特化 | `template<> class Array<bool>` | 特殊类型优化 |
| 偏特化 | `template<typename T> class Array<T*>` | 指针特化 |
| 函数模板特化 | `template<> void print<string>(string)` | 类型特定实现 |

### 17.3 高级模板

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 变参模板 | `template<typename... Args>` | 可变参数 |
| 非类型模板参数 | `template<int N> class Array` | 编译期参数 |
| 模板模板参数 | `template<template<class> class C>` | 容器泛型 |
| SFINAE | `enable_if`, `void_t` | 条件编译 |
| Concepts (C++20) | `template<Sortable T>` | 约束模板 |
| 折叠表达式 | `(args + ...)` | 变参展开 |

---

## 18. 缺失的STL特性

### 18.1 容器 ⚠️ 中等缺失

| 缺失场景 | 说明 | 常见用途 |
|---------|------|---------|
| std::array | 固定大小数组 | 替代C数组 |
| std::list | 双向链表 | 频繁插删 |
| std::deque | 双端队列 | 队列实现 |
| std::map | 有序映射 | 配置/索引 |
| std::unordered_map | 哈希映射 | 高性能查找 |
| std::stack / queue | 适配器 | 算法实现 |
| std::priority_queue | 优先队列 | 调度/排序 |
| std::pair / tuple | 组合类型 | 多返回值 |

### 18.2 迭代器 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 自定义迭代器 | `class Iterator` 实现 | 容器封装 |
| begin() / end() | 迭代器接口 | 范围for |
| const迭代器 | `cbegin()` / `cend()` | 常量遍历 |
| 反向迭代器 | `rbegin()` / `rend()` | 反向遍历 |

### 18.3 C++17/20容器

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| std::optional | 可选值 | 空值表示 |
| std::variant | 类型安全union | 多态替代 |
| std::any | 任意类型 | 类型擦除 |
| std::string_view | 字符串视图 | 零拷贝 |
| std::span (C++20) | 数组视图 | 安全数组 |

---

## 19. 缺失的内存管理场景

### 19.1 智能指针扩展

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| std::weak_ptr | 弱引用 | 循环引用解决 |
| std::make_shared | 高效创建 | 最佳实践 |
| std::make_unique | 高效创建 | 最佳实践 |
| 自定义删除器 | `shared_ptr<T>(p, deleter)` | 资源管理 |
| enable_shared_from_this | 从this获取shared_ptr | 回调常用 |

### 19.2 原始内存操作

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| new / delete | 动态分配 | C++基础 |
| new[] / delete[] | 数组分配 | 数组管理 |
| placement new | 指定位置构造 | 内存池 |
| 自定义allocator | 内存分配策略 | 高性能 |

---

## 20. 缺失的并发特性 ⚠️ 重要缺失

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| std::thread | 线程创建 | 并发基础 |
| std::mutex | 互斥锁 | 线程安全 |
| std::lock_guard | RAII锁 | 安全加锁 |
| std::unique_lock | 灵活锁 | 条件变量 |
| std::condition_variable | 条件变量 | 线程同步 |
| std::atomic | 原子操作 | 无锁编程 |
| std::async / future | 异步任务 | 任务并行 |
| std::promise | 异步结果 | 跨线程通信 |
| thread_local | 线程局部 | 线程隔离 |

---

## 21. 缺失的C++17/20/23特性

### 21.1 C++17

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 结构化绑定 | `auto [x, y] = pair;` | 解包便利 |
| if constexpr | 编译期分支 | 模板简化 |
| 折叠表达式 | 变参模板展开 | 泛型编程 |
| inline变量 | 头文件变量定义 | ODR解决 |
| [[nodiscard]] | 强制使用返回值 | 错误预防 |
| [[maybe_unused]] | 抑制警告 | 调试代码 |
| std::filesystem | 文件系统 | 文件操作 |

### 21.2 C++20

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| Concepts | 模板约束 | 更好错误提示 |
| Ranges | 范围库 | 函数式编程 |
| Coroutines | 协程 | 异步编程 |
| Modules | 模块系统 | 编译加速 |
| std::format | 格式化 | 字符串格式化 |
| operator<=> | 三路比较 | 简化比较 |

---

## 22. 缺失的代码组织场景

### 22.1 预处理器

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 条件编译 | `#ifdef DEBUG` | 调试/发布 |
| 宏函数 | `#define MAX(a,b)` | C兼容代码 |
| 宏展开测试 | 宏参数副作用 | 测试复杂度 |
| #pragma | 编译器指令 | 平台特定 |

### 22.2 链接与作用域

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| extern变量 | 跨文件变量 | 全局状态 |
| extern "C" | C链接 | C库交互 |
| 匿名命名空间 | `namespace { }` | 内部链接 |
| 内联命名空间 | `inline namespace v1` | 版本控制 |

### 22.3 编译单元

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 头文件/源文件分离 | 模板特化问题 | 链接错误 |
| ODR违规 | 多定义问题 | 难以调试 |
| 前向声明使用 | 减少依赖 | 编译速度 |

---

## 23. 缺失的数据类型场景

### 23.1 基本类型变体

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| unsigned类型 | `unsigned int`, `size_t` | 无符号运算 |
| long / long long | 大整数 | 64位数据 |
| char / wchar_t | 字符类型 | 字符处理 |
| char16_t / char32_t | Unicode字符 | 国际化 |
| std::byte (C++17) | 字节类型 | 二进制数据 |

### 23.2 数组与指针

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| C风格数组 | `int arr[10]` | C兼容 |
| 多维数组 | `int arr[3][4]` | 矩阵运算 |
| 数组指针 | `int (*p)[10]` | 数组传递 |
| 指针数组 | `int* arr[10]` | 字符串数组 |
| void指针 | `void*` | 泛型C代码 |
| const指针 | `const int*` vs `int* const` | 常量语义 |

### 23.3 字符串类型

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| C字符串 | `const char*` | C库交互 |
| 原始字符串字面量 | `R"(raw string)"` | 正则/路径 |
| 宽字符串 | `L"wide"` | Unicode |
| u8/u16/u32字符串 | UTF编码 | 国际化 |

---

## 24. 缺失的设计模式场景

| 缺失场景 | 说明 | 影响 |
|---------|------|------|
| 单例模式 | `static Instance& get()` | 全局访问点 |
| 工厂模式 | `static Product* create()` | 对象创建 |
| 观察者模式 | 事件订阅 | 解耦通知 |
| 策略模式 | 算法封装 | 行为变化 |
| 装饰器模式 | 动态增强 | 功能扩展 |
| 访问者模式 | 双分派 | 类型操作 |
| CRTP | 静态多态 | 编译期多态 |
| Pimpl | 实现隐藏 | ABI稳定 |

---

## 25. 缺失的测试特殊场景

### 25.1 难以测试的代码

| 缺失场景 | 说明 | 测试挑战 |
|---------|------|---------|
| 私有方法测试 | 无法直接访问 | 需要friend或重构 |
| 静态方法mock | 无法虚函数替换 | 需要模板注入 |
| 单例测试 | 全局状态 | 状态隔离 |
| 系统调用 | 文件/网络/时间 | 需要mock |
| 随机数 | 不确定性 | 需要seed控制 |
| 线程安全测试 | 竞态条件 | 需要压力测试 |

### 25.2 边界情况

| 缺失场景 | 说明 | 测试需求 |
|---------|------|---------|
| 内存耗尽 | new失败 | bad_alloc测试 |
| 栈溢出 | 深递归 | 递归限制 |
| 整数溢出(unsigned) | 无异常wrap | 行为验证 |
| 浮点特殊值 | subnormal, denormal | 精度测试 |

---

## 26. 缺失场景优先级汇总

### P0 - 必须补充 (严重影响生产使用)

| 场景类别 | 具体场景 | 原因 |
|---------|---------|------|
| 移动语义 | 右值引用、std::move | C++11核心，现代代码必用 |
| 拷贝控制 | 拷贝/移动构造赋值 | Rule of 5资源管理 |
| enum class | 强类型枚举 | 现代C++标准实践 |
| 静态成员 | static函数/变量 | 工厂模式、单例 |
| 相等比较 | operator== | STL容器要求 |
| 迭代器 | begin/end | 范围for循环 |

### P1 - 应该补充 (常见项目需要)

| 场景类别 | 具体场景 | 原因 |
|---------|---------|------|
| 函数模板 | 独立泛型函数 | 泛型库常用 |
| 模板特化 | 全特化/偏特化 | 类型适配 |
| noexcept | 异常规范 | 移动语义要求 |
| 流运算符 | operator<< | 日志/调试 |
| std::optional | 可选值 | C++17标准 |
| 多线程基础 | mutex, thread | 并发程序 |

### P2 - 建议补充 (完整性)

| 场景类别 | 具体场景 | 原因 |
|---------|---------|------|
| constexpr | 编译期计算 | 性能优化 |
| 友元 | friend函数/类 | 封装访问 |
| 变参模板 | 可变参数 | 泛型库 |
| weak_ptr | 循环引用 | 资源管理 |

---

# 第三部分：新增测试代码

以下是新增的 4 个测试模块，覆盖之前缺失的场景。

## 29. 新增模块：modern_cpp

**文件**: `inc/modern_cpp.h`, `src/modern_cpp.cpp`

### 覆盖场景

| 场景 | 代码示例 | 说明 |
|-----|---------|------|
| **enum class** | `enum class Color { Red, Green }` | 强类型枚举 |
| **enum 位标志** | `enum class Permission : unsigned int` | 位运算枚举 |
| **constexpr 函数** | `constexpr int constexprFactorial(int n)` | 编译期计算 |
| **constexpr 类** | `class ConstexprPoint` | constexpr成员函数 |
| **Rule of 5** | `class Buffer` | 完整拷贝/移动控制 |
| **移动构造** | `Buffer(Buffer&& other) noexcept` | 移动语义 |
| **移动赋值** | `Buffer& operator=(Buffer&&) noexcept` | 移动赋值 |
| **noexcept** | `void swap(Buffer&) noexcept` | 异常规范 |
| **static成员函数** | `static int instanceCount()` | 静态方法 |
| **static成员变量** | `static int instanceCount_` | 静态数据 |
| **static工厂方法** | `static Counter createNamed(...)` | 工厂模式 |
| **std::optional** | `std::optional<int> parseInt(...)` | C++17可选值 |
| **结构化绑定返回** | `struct Result { bool success; ... }` | 多返回值 |
| **= delete** | `NonCopyable(const NonCopyable&) = delete` | 禁用函数 |
| **final** | `class FinalClass final` | 禁止继承 |
| **委托构造** | `DelegatingCtor() : DelegatingCtor(0, "")` | 构造委托 |
| **继承构造** | `using BaseWithCtors::BaseWithCtors` | 继承构造函数 |

---

## 30. 新增模块：operators

**文件**: `inc/operators.h`, `src/operators.cpp`

### 覆盖场景

| 场景 | 代码示例 | 说明 |
|-----|---------|------|
| **算术运算符** | `Fraction::operator+/-/*//` | 四则运算 |
| **复合赋值** | `Fraction::operator+=/` | 复合赋值 |
| **比较运算符** | `operator==, !=, <, >, <=, >=` | 完整比较 |
| **一元运算符** | `Fraction::operator-()` | 一元负号 |
| **递增递减** | `operator++/--` 前置/后置 | 自增自减 |
| **类型转换** | `explicit operator double()` | 显式转换 |
| **bool转换** | `explicit operator bool()` | 布尔转换 |
| **流运算符** | `friend operator<</>>`  | 输入输出 |
| **友元运算符** | `friend Vector2D operator*(double, Vector2D)` | 友元重载 |
| **函数调用()** | `SmartInt::operator()(int, int)` | 仿函数 |
| **函数对象** | `class Negate, Square, Add, Multiply` | 谓词/函数对象 |
| **带状态仿函数** | `class Accumulator` | 有状态函数对象 |
| **解引用运算符** | `SmartPointer::operator*/->` | 智能指针模拟 |
| **索引运算符()** | `Matrix2x2::operator()(row, col)` | 矩阵索引 |
| **自定义String类** | `class String` 完整运算符 | 字符串类 |
| **模板Optional** | `Optional<T>::operator*/->` | 可选值包装 |
| **比较器模板** | `LessComparator<T>, GreaterComparator<T>` | 排序比较器 |

---

## 31. 新增模块：templates_advanced

**文件**: `inc/templates_advanced.h`, `src/templates_advanced.cpp`

### 覆盖场景

| 场景 | 代码示例 | 说明 |
|-----|---------|------|
| **函数模板** | `template<typename T> T maxValue(T, T)` | 泛型函数 |
| **多类型模板** | `template<typename T, typename U> auto add(T, U)` | 多类型参数 |
| **模板默认参数** | `template<typename T, typename Comp = std::less<T>>` | 默认类型 |
| **函数模板特化** | `template<> string toString<bool>(...)` | 全特化 |
| **类模板特化** | `template<> class TypeInfo<int>` | 类全特化 |
| **类模板偏特化** | `template<typename T> class TypeInfo<T*>` | 指针偏特化 |
| **数组偏特化** | `template<typename T, size_t N> class TypeInfo<T[N]>` | 数组偏特化 |
| **非类型模板参数** | `template<typename T, size_t N> class FixedArray` | 编译期常量 |
| **编译期计算** | `Factorial<N>::value`, `Fibonacci<N>::value` | 模板递归 |
| **变参模板** | `template<typename... Args> T sum(Args...)` | 可变参数 |
| **参数包展开** | `sum(first, rest...)` | 递归展开 |
| **sizeof...** | `sizeof...(Args)` | 参数包大小 |
| **SimpleTuple** | `class SimpleTuple<Head, Tail...>` | 变参类模板 |
| **SFINAE** | `enable_if<is_integral<T>::value, T>` | 条件编译 |
| **类型萃取** | `is_integral, is_floating_point` | 类型检测 |
| **void_t** | `std::void_t<decltype(...)>` | 检测表达式 |
| **模板模板参数** | `template<template<class,class> class Container>` | 容器泛型 |
| **工厂模板** | `Factory<T>::createUnique(args...)` | 完美转发工厂 |
| **编译期素数** | `IsPrime<N>::value` | 递归模板 |
| **别名模板** | `template<typename T> using Vec = vector<T>` | 类型别名 |

---

## 32. 新增模块：iterators

**文件**: `inc/iterators.h`, `src/iterators.cpp`

### 覆盖场景

| 场景 | 代码示例 | 说明 |
|-----|---------|------|
| **前向迭代器** | `SimpleList::Iterator` | forward_iterator |
| **随机访问迭代器** | `DynamicArray::Iterator` | random_access |
| **const迭代器** | `ConstIterator` | 常量遍历 |
| **反向迭代器** | `reverse_iterator` | std::reverse_iterator |
| **begin/end** | `begin(), end(), cbegin(), cend()` | 迭代器接口 |
| **rbegin/rend** | `rbegin(), rend()` | 反向迭代 |
| **迭代器特性** | `iterator_category, value_type` | iterator_traits |
| **自定义链表** | `SimpleList<T>` | 链表+迭代器 |
| **自定义数组** | `DynamicArray<T>` | 动态数组+迭代器 |
| **std::map封装** | `Dictionary<K,V>` | 有序映射 |
| **std::unordered_map封装** | `HashMap<K,V>` | 哈希映射 |
| **范围生成器** | `Range(start, end, step)` | Python风格range |
| **过滤迭代器** | `FilterIterator<Iter, Pred>` | 迭代器适配器 |
| **FilterView** | `filter(container, predicate)` | 惰性过滤视图 |
| **initializer_list** | `DynamicArray({1,2,3})` | 初始化列表构造 |

---

## 33. 更新后的测试矩阵

| 特性 | calculator | array | string | shape | org | converter | validator | **modern** | **operators** | **templates** | **iterators** |
|-----|------------|-------|--------|-------|-----|-----------|-----------|------------|---------------|---------------|---------------|
| 简单函数 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| 函数重载 | | ✓ | ✓ | | | ✓ | ✓ | ✓ | ✓ | ✓ | |
| 默认参数 | ✓ | | ✓ | | | ✓ | | ✓ | | ✓ | |
| 模板类 | | ✓ | | | ✓ | | | | ✓ | ✓ | ✓ |
| 单继承 | | | | ✓ | ✓ | | | ✓ | | | |
| 多层继承 | | | | ✓ | ✓ | | | | | | |
| 多重继承 | | | | ✓ | | | | | | | |
| 抽象类 | | | | ✓ | ✓ | | | ✓ | | | |
| 纯虚函数 | | | | ✓ | ✓ | | | ✓ | | | |
| 异常处理 | ✓ | ✓ | ✓ | | | ✓ | | ✓ | ✓ | ✓ | ✓ |
| 智能指针 | | | | ✓ | ✓ | | | ✓ | ✓ | ✓ | |
| lambda | | ✓ | | | ✓ | | ✓ | | | | ✓ |
| STL容器 | ✓ | ✓ | ✓ | ✓ | ✓ | | ✓ | ✓ | ✓ | ✓ | ✓ |
| **移动语义** | | | | | | | | **✓** | **✓** | | **✓** |
| **拷贝控制** | | | | | | | | **✓** | **✓** | | **✓** |
| **enum class** | | | | | | | | **✓** | | | |
| **static成员** | | | | | | | | **✓** | | | |
| **运算符重载完整** | | [] | | | | | | | **✓** | | **✓** |
| **迭代器** | | | | | | | | | | | **✓** |
| **函数模板** | | | | | | | | | | **✓** | |
| **模板特化** | | | | | | | | | | **✓** | |
| **变参模板** | | | | | | | | | | **✓** | |
| **noexcept** | | | | | | | | **✓** | **✓** | | **✓** |
| **constexpr** | | | | | | | | **✓** | | **✓** | |
| **optional** | | | | | | | | **✓** | **✓** | | |
| **友元** | | | | | | | | | **✓** | | |
| **final/override** | | | | ✓ | | | | **✓** | | | |
| **= delete** | | | | | | | | **✓** | **✓** | | |

---

## 34. 场景覆盖总结

### 新增覆盖的 P0 场景（之前缺失）

| 场景 | 新增文件 | 状态 |
|-----|---------|------|
| 移动语义 | modern_cpp, operators, iterators | ✓ 已覆盖 |
| 拷贝控制 (Rule of 5) | modern_cpp, operators | ✓ 已覆盖 |
| enum class | modern_cpp | ✓ 已覆盖 |
| static成员 | modern_cpp | ✓ 已覆盖 |
| 完整运算符重载 | operators | ✓ 已覆盖 |
| 迭代器 (begin/end) | iterators | ✓ 已覆盖 |

### 新增覆盖的 P1 场景

| 场景 | 新增文件 | 状态 |
|-----|---------|------|
| 函数模板 | templates_advanced | ✓ 已覆盖 |
| 模板特化 | templates_advanced | ✓ 已覆盖 |
| noexcept | modern_cpp, operators | ✓ 已覆盖 |
| std::optional | modern_cpp, operators | ✓ 已覆盖 |
| std::map/unordered_map | iterators | ✓ 已覆盖 |
| 友元 | operators | ✓ 已覆盖 |

### 新增覆盖的 P2 场景

| 场景 | 新增文件 | 状态 |
|-----|---------|------|
| constexpr | modern_cpp, templates_advanced | ✓ 已覆盖 |
| 变参模板 | templates_advanced | ✓ 已覆盖 |
| SFINAE/enable_if | templates_advanced | ✓ 已覆盖 |

---

## 35. 剩余未覆盖场景

以下场景在 C++17 范围内但仍未覆盖（优先级较低）：

| 场景 | 优先级 | 说明 |
|-----|-------|------|
| std::weak_ptr | P2 | 循环引用场景 |
| 多线程 (thread/mutex) | P1 | 需要线程安全测试支持 |
| std::variant | P2 | 类型安全union |
| std::filesystem | P3 | 文件系统操作 |
| std::string_view | P2 | 零拷贝字符串 |
| 嵌套类 | P3 | 类内定义类 |
| 位域 | P3 | 极少使用 |

这些可根据实际需求后续补充。

---

## 27. 建议新增的测试代码

### 27.1 建议新增文件：`modern_cpp.h/cpp`

覆盖场景：
- 移动语义（移动构造/赋值）
- noexcept规范
- constexpr函数
- enum class
- 静态成员函数/变量
- auto/decltype

### 27.2 建议新增文件：`operators.h/cpp`

覆盖场景：
- 完整运算符重载（==, <, +, +=, <<, ()）
- 类型转换运算符
- 友元运算符

### 27.3 建议新增文件：`templates_advanced.h/cpp`

覆盖场景：
- 函数模板
- 模板特化
- 变参模板
- SFINAE

### 27.4 建议新增文件：`containers.h/cpp`

覆盖场景：
- 自定义迭代器
- begin/end接口
- std::optional使用
- std::map/unordered_map

### 27.5 建议新增文件：`concurrency.h/cpp`

覆盖场景：
- std::thread基础
- std::mutex保护
- std::atomic使用

---

## 28. 完整测试矩阵（更新版）

| 特性 | 当前覆盖 | 缺失 | 优先级 |
|-----|---------|------|-------|
| 基础函数 | ✓ | - | - |
| 函数重载 | ✓ | - | - |
| 默认参数 | ✓ | - | - |
| const成员 | ✓ | - | - |
| 虚函数 | ✓ | - | - |
| 纯虚函数 | ✓ | - | - |
| 单继承 | ✓ | - | - |
| 多重继承 | ✓ | - | - |
| 模板类 | ✓ | - | - |
| 异常处理 | ✓ | - | - |
| 智能指针 | ✓部分 | weak_ptr | P1 |
| Lambda | ✓部分 | mutable lambda | P2 |
| **移动语义** | ✗ | 全部 | **P0** |
| **拷贝控制** | ✗ | 全部 | **P0** |
| **enum class** | ✗ | 全部 | **P0** |
| **静态成员** | ✗ | 全部 | **P0** |
| **运算符重载** | ✓部分 | ==,<,+,<<等 | **P0** |
| **迭代器** | ✗ | 全部 | **P0** |
| 函数模板 | ✗ | 全部 | P1 |
| 模板特化 | ✗ | 全部 | P1 |
| noexcept | ✗ | 全部 | P1 |
| constexpr | ✗ | 全部 | P2 |
| 友元 | ✗ | 全部 | P2 |
| 多线程 | ✗ | 全部 | P1 |
| optional/variant | ✗ | 全部 | P1 |
| Concepts | ✗ | 全部 | P3 |
| **文件结构** | ✗ | 全部 | **P0** |

---

# 第四部分：复杂文件结构场景

## 36. 复杂文件结构模块

文件已整合到 `example/src/` 和 `example/inc/` 目录下。

**目录结构**:
```
example/
├── inc/
│   ├── mylib/               # 公开API（外部使用）
│   │   ├── api.h
│   │   └── types.h
│   └── ... (其他头文件)
├── src/
│   ├── core/                # 核心模块
│   │   ├── internal.h       # 内部头文件
│   │   ├── engine.h/.cpp
│   │   └── detail/
│   │       └── scheduler.h/.cpp
│   ├── utils/               # 工具模块
│   │   ├── logger.h/.cpp
│   │   └── internal/
│   │       └── buffer.h/.cpp
│   ├── modules/
│   │   ├── network/         # 网络模块
│   │   │   ├── connection.h/.cpp
│   │   │   └── protocol/
│   │   │       └── parser.h/.cpp
│   │   └── storage/         # 存储模块
│   │       ├── database.h/.cpp
│   │       └── impl/
│   │           └── sqlite_impl.h/.cpp
│   ├── common/              # 公共定义
│   │   ├── constants.h
│   │   ├── macros.h
│   │   └── platform/
│   │       ├── linux.h
│   │       └── windows.h
│   └── ... (其他源文件)
└── ...
```

### 覆盖场景

| 编号 | 场景 | 代码示例 | 说明 |
|-----|------|---------|------|
| F1 | 同目录引用 | `#include "engine.h"` | 基本引用 |
| F2 | 子目录引用 | `#include "detail/scheduler.h"` | 向下引用 |
| F3 | 父目录引用 | `#include "../engine.h"` | 1层上跳 |
| F4 | 2层父目录 | `#include "../../utils/logger.h"` | 2层上跳 |
| F5 | 3层父目录 | `#include "../../../common/constants.h"` | 3层上跳 |
| F6 | 4层引用 | `#include "../../../../inc/mylib/types.h"` | 4层引用 |
| F7 | 跨模块引用 | `network/` → `storage/` | 模块间依赖 |
| F8 | 内部头文件 | `src/core/internal.h` | 非 inc 头文件 |
| F9 | 公开/内部分离 | `include/` vs `src/*.h` | 接口隔离 |
| F10 | 条件编译引用 | `#ifdef __linux__` | 平台头文件 |
| F11 | pimpl模式 | `class Impl; unique_ptr<Impl>` | 实现隐藏 |

### 引用路径深度统计

| 深度 | 文件示例 | 引用示例 |
|-----|---------|---------|
| 1层 | `core/engine.cpp` | `#include "../common/constants.h"` |
| 2层 | `core/detail/scheduler.cpp` | `#include "../../common/constants.h"` |
| 3层 | `modules/network/protocol/parser.cpp` | `#include "../../../common/constants.h"` |
| 4层 | `modules/network/protocol/parser.h` | `#include "../../../../inc/mylib/types.h"` |

### 文件清单

**头文件 (15个)**:
| 文件 | 类型 | 路径深度 |
|-----|------|---------|
| `src/common/constants.h` | 公共 | 2 |
| `src/common/macros.h` | 公共 | 2 |
| `src/common/platform/linux.h` | 平台 | 3 |
| `src/common/platform/windows.h` | 平台 | 3 |
| `inc/mylib/types.h` | 公开API | 2 |
| `inc/mylib/api.h` | 公开API | 2 |
| `src/core/internal.h` | 内部 | 2 |
| `src/core/engine.h` | 内部 | 2 |
| `src/core/detail/scheduler.h` | 内部 | 3 |
| `src/utils/logger.h` | 内部 | 2 |
| `src/utils/internal/buffer.h` | 内部 | 3 |
| `src/modules/network/connection.h` | 内部 | 3 |
| `src/modules/network/protocol/parser.h` | 内部 | 4 |
| `src/modules/storage/database.h` | 内部 | 3 |
| `src/modules/storage/impl/sqlite_impl.h` | 内部 | 4 |

**源文件 (8个)**:
| 文件 | 引用的相对路径数量 |
|-----|-------------------|
| `src/core/engine.cpp` | 6 |
| `src/core/detail/scheduler.cpp` | 5 |
| `src/utils/logger.cpp` | 3 |
| `src/utils/internal/buffer.cpp` | 4 |
| `src/modules/network/connection.cpp` | 8 |
| `src/modules/network/protocol/parser.cpp` | 7 |
| `src/modules/storage/database.cpp` | 6 |
| `src/modules/storage/impl/sqlite_impl.cpp` | 9 |

---

## 37. 更新后的完整测试矩阵

| 特性 | calc | array | string | shape | org | conv | valid | modern | ops | tmpl | iter | **complex** |
|-----|------|-------|--------|-------|-----|------|-------|--------|-----|------|------|-------------|
| 简单函数 | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| 模板类 | | ✓ | | | ✓ | | | | ✓ | ✓ | ✓ | |
| 单继承 | | | | ✓ | ✓ | | | ✓ | | | | ✓ |
| 移动语义 | | | | | | | | ✓ | ✓ | | ✓ | ✓ |
| enum class | | | | | | | | ✓ | | | | ✓ |
| static成员 | | | | | | | | ✓ | | | | ✓ |
| **同目录引用** | | | | | | | | | | | | **✓** |
| **子目录引用** | | | | | | | | | | | | **✓** |
| **1层父目录** | | | | | | | | | | | | **✓** |
| **2层父目录** | | | | | | | | | | | | **✓** |
| **3层父目录** | | | | | | | | | | | | **✓** |
| **4层父目录** | | | | | | | | | | | | **✓** |
| **跨模块引用** | | | | | | | | | | | | **✓** |
| **内部头文件** | | | | | | | | | | | | **✓** |
| **公开/内部分离** | | | | | | | | | | | | **✓** |
| **条件编译引用** | | | | | | | | | | | | **✓** |
| **pimpl模式** | | | | | | | | | | | | **✓** |

---

## 38. 文件结构场景总结

### 新增覆盖的 P0 场景

| 场景 | 说明 | 状态 |
|-----|------|------|
| 复杂目录层级 | 4层深度嵌套 | ✓ 已覆盖 |
| 相对路径引用 | 1-4层 `../` 引用 | ✓ 已覆盖 |
| 头文件分散 | .h 文件在 src 各处 | ✓ 已覆盖 |
| 公开/内部分离 | inc/mylib/ vs src/*.h | ✓ 已覆盖 |
| 跨模块依赖 | network ↔ storage | ✓ 已覆盖 |

### UTAgent 需要支持的能力

1. **路径解析**：正确解析 `../`, `../../` 等相对路径
2. **头文件定位**：在非标准位置（非 inc/）查找头文件
3. **依赖分析**：跨多层目录的依赖追踪
4. **模块识别**：识别公开接口与内部实现的边界
5. **条件编译**：处理 `#ifdef` 分支的头文件

