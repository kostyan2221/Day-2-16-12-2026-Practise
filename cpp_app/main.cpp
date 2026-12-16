#include <iostream>
#include <memory>
#include <windows.h>

#include "cli.hpp"
#include "events.hpp"
#include "logger.hpp"
#include "manager.hpp"
#include "storage.hpp"

using namespace taskflow;

int main() {
    SetConsoleOutputCP(CP_UTF8);

    auto storage = std::make_unique<CsvStorage>("data/tasks.csv");
    EventBus bus;
    Logger logger("logs/taskflow.log");

    // Логирование через EventBus (подписываем логгер на события)
    bus.subscribe("task_added", [&](const std::string& p) { logger.info("task_added: " + p); });
    bus.subscribe("task_completed", [&](const std::string& p) { logger.info("task_completed: " + p); });
    bus.subscribe("task_deleted", [&](const std::string& p) { logger.info("task_deleted: " + p); });
    bus.subscribe("task_restored", [&](const std::string& p) { logger.info("task_restored: " + p); });

    TaskManager manager(storage.get(), &bus);

    // Автосохранение через событие (менеджер сам storage.save_all не вызывает)
    auto persist = [&](const std::string&) {
        storage->save_all(manager.get_all_tasks());
    };
    for (const char* ev : {"task_added", "task_completed", "task_deleted", "task_restored"}) {
        bus.subscribe(ev, persist);
    }

    CLIController cli(manager);
    cli.run();
    return 0;
}
