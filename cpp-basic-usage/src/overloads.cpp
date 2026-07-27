// overloads.cpp
// 演示函数重载、运算符重载与模板/非模板重载解析，逐行注释

#include <iostream> // std::cout
#include <string>   // std::string

// 普通函数重载：不同参数签名的同名函数
void print(int x) { // 接受 int
    std::cout << "print(int): " << x << "\n"; // 打印整型
}

void print(const std::string& s) { // 接受 const std::string&
    std::cout << "print(string): " << s << "\n"; // 打印字符串
}

// 自定义类型 Point
struct Point {
    int x, y; // 成员 x,y
};

// 运算符重载：为 Point 定义加法运算
Point operator+(const Point& a, const Point& b) {
    // 返回新的 Point，其坐标为对应相加
    return {a.x + b.x, a.y + b.y};
}

// 函数模板：通用的 identity
template<typename T>
T identity(T v) { return v; }

// 非模板的特化重载（非模板函数优先于模板匹配）
int identity(int v) { return v + 1; } // 对 int 有不同实现

int main() {
    print(10); // 调用 print(int)
    print(std::string("hi")); // 调用 print(string)

    Point a{1,2}, b{3,4}; // 初始化 Point
    Point c = a + b; // 使用 operator+
    std::cout << "Point c: (" << c.x << "," << c.y << ")\n";

    // 重载解析示例：identity(2) 调用非模板 int 版本
    std::cout << "identity(2) = " << identity(2) << "\n";
    // identity(2.5) 调用模板版本（double）
    std::cout << "identity(2.5) = " << identity(2.5) << "\n";

    return 0; // 结束
}


/* English translation of comments:
 overloads.cpp
 - Demonstrates function overloading, operator overloading and resolution between template and non-template overloads.

 // Includes
 - <iostream>: std::cout
 - <string>: std::string

 // print overloads
 - void print(int): accepts int and prints it
 - void print(const std::string&): accepts string reference and prints it

 // Point and operator+
 - struct Point { int x,y; }
 - operator+(const Point&, const Point&): returns a new Point with summed coordinates

 // identity template and non-template overload
 - template<typename T> T identity(T): generic identity
 - int identity(int): non-template overload for int which takes precedence for int arguments

 // main demonstrates calls and overload resolution
 */
