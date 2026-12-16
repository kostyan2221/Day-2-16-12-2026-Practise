#include <iostream>
#include <windows.h>
#include "manager.hpp"

using namespace taskflow;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    TaskManager mgr;

    std::cout << "=== Добавление задач ===\n";
    auto r1 = mgr.add_task("Купить хлеб", 2, {"быт"});
    auto r2 = mgr.add_task("Сделать лабу", 4, {"учёба", "срочно"});
    auto r3 = mgr.add_task("ab", 2);                       // короткий
    auto r4 = mgr.add_task("Позвонить", 99);               // приоритет
    auto r5 = mgr.add_task("Погулять", 1, {"", "спорт"});  // пустой тег

    for (const auto& r : {r1, r2, r3, r4, r5}) {
        std::cout << "  ok=" << r.first << " | " << r.second << "\n";
    }

    std::cout << "\n=== Все задачи ===\n";
    for (const auto& t : mgr.get_all_tasks()) {
        std::cout << "  id=" << t.id << " title=" << t.title
                  << " priority=" << static_cast<int>(t.priority)
                  << " done=" << t.is_done << "\n";
    }

    std::cout << "\n=== Завершаем id=1 ===\n";
    auto c = mgr.complete_task(1);
    std::cout << "  ok=" << c.first << " | " << c.second << "\n";

    std::cout << "\n=== Удаляем id=2 ===\n";
    auto d = mgr.delete_task(2);
    std::cout << "  ok=" << d.first << " | " << d.second << "\n";

    std::cout << "\n=== Поиск по 'хле' ===\n";
    for (const auto& t : mgr.search_by_title("хле")) {
        std::cout << "  " << t.title << "\n";
    }

    std::cout << "\n=== Статистика ===\n";
    auto s = mgr.get_stats();
    std::cout << "  total=" << s.total << " done=" << s.done
              << " remaining=" << s.remaining << "\n";

    return 0;
}