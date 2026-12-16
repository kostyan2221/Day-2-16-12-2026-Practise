#include <iostream>
#include <windows.h>
#include "config.hpp"
#include "models.hpp"
#include "contracts.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::cout << taskflow::get_banner() << std::endl;

    taskflow::Task sample;
    sample.id = 1;
    sample.title = "Demo";
    sample.priority = taskflow::Priority::HIGH;
    std::cout << "Sample task: " << sample.title
              << " (priority=" << static_cast<int>(sample.priority) << ")"
              << std::endl;
    return 0;
}