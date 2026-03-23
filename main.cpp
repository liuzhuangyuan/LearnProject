#include <iostream>
#include <memory>
#include <tuple>
#include <map>
#include <string>
#include <functional>

void use_unique_ptr() {
    std::unique_ptr<std::string> ptrA { new std::string("Hello unique_ptr!") };
    std::cout << "ptrA:" << ptrA->c_str() << std::endl;
    ptrA = std::make_unique<std::string>("Hello World!");  // 推荐的现代写法
    std::cout << "ptrA:" << *ptrA << std::endl;
    ptrA.reset();
    // std::cout << "ptrA:" << ptrA->c_str() << std::endl;   // 再使用就会报错
}

template<typename T, typename U>
auto add3(T x, U y){
    return x + y;
}

void use_decltype() {
    /*
     * decltype 关键字是为了解决 auto 关键字只能对变量进行类型推导的缺陷而出现的。
     * 它的用法和 typeof 很相似：
     * decltype(表达式)
     */
    auto x = 1;
    auto y = 2;
    decltype(x+y) z;

    if (std::is_same<decltype(x), int>::value)
        std::cout << "type x == int" << std::endl;
    if (std::is_same<decltype(x), float>::value)
        std::cout << "type x == float" << std::endl;
    if (std::is_same<decltype(x), decltype(z)>::value)
        std::cout << "type z == type x" << std::endl;

    /* C++11 还引入了一个叫做尾返回类型（trailing return type），利用 auto 关键字将返回类型后置
        template<typename T, typename U>
        auto add2(T x, U y) -> decltype(x+y){
            return x + y;
        }
    // 从 C++14 开始是可以直接让普通函数具备返回值推导，因此下面的写法变得合法：
        template<typename T, typename U>
        auto add3(T x, U y){
            return x + y;
        }
    */
    auto q = add3<double, int>(1.0, 2);
    if (std::is_same<decltype(q), double>::value) {
        std::cout << "q is double: "<< q << std::endl;
    }
}

std::tuple<int, double, std::string> f() {
    return std::make_tuple(1, 2.3, "456");
}

void use_tuple() {
    auto [x, y, z] = f();
    std::cout << x << ", " << y << ", " << z << std::endl;
    if (std::is_same<decltype(z), std::string>::value)
        std::cout << "type z == string" << std::endl;
}

void q_1() {
    /*
     * 使用结构化绑定，仅用一行函数内代码实现如下函数：
    template <typename Key, typename Value, typename F>
    void update(std::map<Key, Value>& m, F foo) {
        // TODO:
    }
    int main() {
        std::map<std::string, long long int> m {
            {"a", 1},
            {"b", 2},
            {"c", 3}
        };
        update(m, [](std::string key) {
            return std::hash<std::string>{}(key);
        });
        for (auto&& [key, value] : m)
            std::cout << key << ":" << value << std::endl;
    }
     */


    std::map<std::string, long long int> m {
                {"a", 1},
                {"b", 2},
                {"c", 3}
    };
    auto foo = [](const std::string& key) -> long long int {
        return std::hash<std::string>{}(key);
    };
    //
    for (auto&& [key, value] : m) value = foo(key);

    for (auto&& [key, value] : m)
        std::cout << key << ":" << value << std::endl;
}

template <typename ... T>
auto q2_sum(T ... arg) {
    return (arg + ...)/sizeof...(arg);
}

void q_2() {
    /*
     * 尝试用折叠表达式实现用于计算均值的函数，传入允许任意参数。
     */
    std::cout << q2_sum(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) << std::endl;
}

int main() {
    use_unique_ptr();
    use_decltype();
    use_tuple();

    q_1();
    q_2();
    return 0;
}