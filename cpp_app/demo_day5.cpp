#include <fstream>
#include <iostream>
#include <windows.h>
#include <filesystem>

#include "exceptions.hpp"
#include "logger.hpp"
#include "manager.hpp"
#include "storage.hpp"

using namespace taskflow;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Logger logger;
    const std::string path = "data/demo_tasks.csv";
    std::remove(path.c_str());

    std::cout << "=== Создаём 3 задачи и сохраняем ===\n";
    CsvStorage storage(path);
    TaskManager mgr(&logger, &storage);
    mgr.add_task("Купить хлеб", 2, {"быт"});
    mgr.add_task("Сделать лабу", 4, {"учёба", "срочно"});
    mgr.add_task("Позвонить маме", 3, {"семья"});
    std::cout << "Сохранено задач: " << mgr.get_all_tasks().size() << "\n";

    std::cout << "\n=== Перезапуск (новый менеджер с тем же файлом) ===\n";
    CsvStorage storage2(path);
    TaskManager mgr2(&logger, &storage2);
    for (const auto& t : mgr2.get_all_tasks()) {
        std::cout << "  id=" << t.id << " title=" << t.title
                  << " priority=" << static_cast<int>(t.priority)
                  << " done=" << t.is_done << "\n";
    }

    std::cout << "\n=== Добавляем 4-ю задачу (next_id) ===\n";
    auto nt = mgr2.add_task("Новая задача", 1);
    std::cout << "Новый id: " << nt.id << " (ожидается 4)\n";

    std::cout << "\n=== Ломаем файл и проверяем StorageError ===\n";
    {
        std::ofstream bad(path);
        bad << "это;не;валидный\n";
    }
    try {
        CsvStorage broken(path);
        broken.load_all();
        std::cout << "[FAIL] StorageError не выброшен\n";
    } catch (const StorageError& e) {
        std::cout << "[OK] StorageError: " << e.what() << "\n";
    }

    std::cout << "\n=== Проверяем бэкап ===\n";
    std::cout << "Бэкап существует: " << std::filesystem::exists("data/demo_tasks.bak") << "\n";
    return 0;
}

