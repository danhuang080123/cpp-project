// templates.cpp
// 演示 C++ 模板（template）的常见用法，逐行注释以便学习
// 编译：g++ -std=c++20 -O2 templates.cpp

// 引入概念与容器等标准库头文件
#include <concepts> // C++20 概念（concepts）支持
#include <iostream> // 输入输出流
#include <string>   // std::string 类型
#include <type_traits> // 类型特征（用于向后兼容的 is_integral/enable_if）
#include <vector>   // std::vector 容器

// 函数模板示例：template<typename T> 表示 T 是类型参数
template<typename T>
T my_max(T a, T b) { // 参数 a,b: 类型为 T，返回类型为 T
    // 使用三元表达式比较并返回较大值
    return (a < b) ? b : a;
}

// 类模板示例：SimpleStack 可用于任意类型 T
template<typename T>
struct SimpleStack {
    // using 为类型别名，将 value_type 定义为模板参数 T
    using value_type = T;

    // push 将值添加到内部 vector（按 const 引用传递以避免拷贝）
    void push(const T& v) { data.push_back(v); }

    // pop 返回栈顶元素并移除（按值返回）
    T pop() { T v = data.back(); data.pop_back(); return v; }

private:
    std::vector<T> data; // 内部用 vector<T> 存储元素
};

// 别名模板：Vec<int> 等价于 std::vector<int>
template<typename T>
using Vec = std::vector<T>;

// 非类型模板参数：N 必须是编译期常量
template<int N>
struct FixedArray {
    int data[N]; // 编译期大小数组
};

// 可变参数模板：接收任意数量和类型的参数
template<typename... Ts>
void print_all(const Ts&... args) {
    // 折叠表达式：依次输出每个参数，多个参数间以空格分隔
    ((std::cout << args << " "), ...);
    std::cout << '\n';
}

// 概念（Concepts）版本（需要编译器和标准库支持 C++20 concepts）:
// template<std::integral T>
// T add_integral(T a, T b) { return a + b; }

// 为了兼容不支持 C++20 concepts 的编译器，这里使用 trait + enable_if 实现等效约束：
// - std::is_integral_v<T> 在 <type_traits> 中提供，编译期为 bool
// - std::enable_if_t<...> 仅在条件为 true 时定义类型，从而约束模板实例化
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
T add_integral(T a, T b) {
    return a + b; // 对整型安全求和
}

int main() {
    // 调用函数模板（编译器会为 int/ double 生成实例化代码）
    std::cout << "my_max(3,7) = " << my_max(3,7) << "\n"; // int
    std::cout << "my_max(2.5, 1.2) = " << my_max(2.5,1.2) << "\n"; // double

    // 使用类模板：SimpleStack<std::string>
    SimpleStack<std::string> s; // s 的元素类型为 std::string
    s.push("hello"); // 将字符串入栈
    s.push("world");
    std::cout << "pop: " << s.pop() << "\n"; // 弹出并打印

    // 使用别名模板 Vec<int>
    Vec<int> v = {1,2,3};
    print_all("Vec contents:", v.size()); // 输出容器大小

    // 固定大小数组示例
    FixedArray<5> fa; // N=5
    fa.data[0] = 42; // 访问元素
    std::cout << "FixedArray first element=" << fa.data[0] << "\n";

    // 可变参数模板示例：不同类型混合输出
    print_all("multiple", "types", 1, 2.3);

    // 概念约束函数调用（仅限整型）
    int x = add_integral(1,2);
    std::cout << "add_integral(1,2)=" << x << "\n";

    return 0; // 正常退出
}


/* English translation of comments:
 templates.cpp
 - Demonstrates common usages of C++ templates with line-by-line comments for learning.
 - Build: g++ -std=c++20 -O2 templates.cpp

 // Includes
 - <concepts>: support for C++20 concepts
 - <iostream>: input/output streams
 - <string>: std::string type
 - <vector>: std::vector container

 // Function template my_max<T>
 - template<typename T>: T is a type parameter
 - my_max(T a, T b): parameters a,b of type T; returns T. Uses ternary operator to return the larger value.

 // Class template SimpleStack<T>
 - value_type alias: defines value_type as the template parameter T
 - push(const T&): push value into internal vector (const ref avoids copy)
 - pop(): pop and return top element by value

 // Alias template Vec<T> equals std::vector<T>

 // Non-type template parameter FixedArray<N>
 - N must be a compile-time constant; data is an array of size N

 // Variadic template print_all
 - Accepts any number of arguments; uses fold expression to print them separated by spaces

 // Concepts
 - template<std::integral T>: constrains T to integral types (C++20 concept form)
 - Fallback implementation uses <type_traits> + std::enable_if to constrain types for compatibility

 // main: demonstrates usage of above templates and prints results
 */
