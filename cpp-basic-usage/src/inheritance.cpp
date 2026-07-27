// inheritance.cpp
// 演示继承、函数隐藏、using 引入基类重载、虚函数覆盖、继承构造函数，逐行注释

#include <iostream>
#include <string>

// 基类 Base
struct Base {
    Base() { std::cout << "Base default ctor\n"; } // 默认构造函数
    Base(int v) { std::cout << "Base(int) ctor: " << v << "\n"; } // 带参构造

    // 两个重载的成员函数 f
    void f(int x) { std::cout << "Base::f(int) = " << x << "\n"; }
    void f(double d) { std::cout << "Base::f(double) = " << d << "\n"; }

    // 虚函数 speak，用于演示运行时多态
    virtual void speak() { std::cout << "Base speak\n"; }
};

// Derived 从 Base 继承
struct Derived : Base {
    using Base::Base; // 继承基类的构造函数（C++11 起）

    // 声明一个与基类同名的 f(int)，这将隐藏基类中所有名为 f 的重载
    void f(int x) { std::cout << "Derived::f(int) = " << x << "\n"; }

    // 如果我们希望保留基类中的其它重载（例如 f(double)），可以显式引入
    using Base::f; // 把 Base::f(double) 引入到 Derived 的作用域

    // 重写虚函数 speak
    void speak() override { std::cout << "Derived speak override\n"; }
};

int main() {
    Derived d(10); // 使用继承的 Base(int) 构造函数初始化 Derived
    d.f(1);         // 调用 Derived::f(int)
    d.f(2.5);       // 调用被 using 引入的 Base::f(double)

    Base* p = &d;   // 基类指针指向派生对象
    p->speak();     // 虚函数，动态绑定到 Derived::speak()

    return 0; // 退出
}


/* English translation of comments:
 inheritance.cpp
 - Demonstrates inheritance, name hiding, using to import base overloads, virtual function overriding, and inheriting constructors.

 // Base
 - Base(): default constructor
 - Base(int): parameterized constructor
 - void f(int), void f(double): two overloaded member functions
 - virtual void speak(): virtual function demonstrating runtime polymorphism

 // Derived
 - using Base::Base: inherit base constructors
 - declaring void f(int) hides all base overloads named f
 - using Base::f: re-introduce base overloads such as f(double)
 - void speak() override: overrides the virtual function

 // main demonstrates calls and polymorphic behavior
 */
