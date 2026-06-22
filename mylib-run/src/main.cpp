#include "mylib/mylib.hpp"

#include <iostream>

int main() {
    mylib::print_version();

    int a = 0;
    int b = 0;

    std::cout << "a: ";
    std::cin >> a;
    std::cout << "b: ";
    std::cin >> b;
    std::cout << "a + b = " << mylib::add(a, b) << std::endl;

    return 0;
}
