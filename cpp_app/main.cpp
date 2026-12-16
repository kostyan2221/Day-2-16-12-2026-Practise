#include <iostream>
#include <windows.h>
#include "config.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::cout << taskflow::get_banner() << std::endl;
    return 0;
}