// using_and_alias.cpp
// 演示 using-declaration、using-directive、类型别名与类中 using 的逐行注释示例

#include <iostream>
#include <string>
#include <vector>

// using-declaration: 只把特定名字引入当前作用域
using std::cout; // 引入 std::cout，这样后面可以直接写 cout
using std::endl; // 引入 std::endl

// 注意：下面这行若取消注释会把 std 命名空间下所有名字引入当前作用域
// 不推荐在头文件或大型项目中使用，因为容易导致名字冲突
// using namespace std;

// 类型别名：把复杂类型起个更容易读的名字
using String = std::string; // String 等价于 std::string
template<typename T>
using Vec = std::vector<T>; // Vec<T> 等价于 std::vector<T>

struct Base {
    void show() { cout << "Base::show\n"; } // 基类成员函数
};

struct Derived : Base {
    using Base::show; // 将 Base::show 引入 Derived，以免被隐藏
    void show(int x) { cout << "Derived::show(" << x << ")\n"; } // 重载 show
};

int main() {
    String s = "hello"; // 使用类型别名 String
    Vec<int> v = {1,2,3}; // 使用别名模板 Vec<int>
    cout << "s=" << s << ", v.size=" << v.size() << endl; // 输出

    Derived d;
    d.show();    // 调用 Base::show（被 using 引入）
    d.show(5);   // 调用 Derived::show(int)

    return 0; // 退出
}


/* English translation of comments:
 using_and_alias.cpp
 - Demonstrates using-declaration, using-directive, type aliases, and using in classes.

 // using-declaration
 - using std::cout; using std::endl; : import specific names so you can write cout/endl directly
 - using namespace std; (commented out): would import entire std namespace; not recommended in headers or large projects

 // type aliases
 - using String = std::string; : alias for std::string
 - template<typename T> using Vec = std::vector<T>; : alias template for vectors

 // class example
 - Derived uses 'using Base::show;' to bring Base::show into Derived scope so it isn't hidden by Derived::show(int)

 // main demonstrates usage of aliases and class using
 */
