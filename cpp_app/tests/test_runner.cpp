// Автономный тестовый раннер для C++ (без внешних библиотек).
#include <cassert>
#include <filesystem>
#include <functional>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "events.hpp"
#include "exceptions.hpp"
#include "manager.hpp"
#include "storage.hpp"
#include "validator.hpp"

using namespace taskflow;

class MockStorage : public IStorage {
public:
    std::vector<Task> mem;
    bool fail_on_save = false;
    int save_calls = 0;

    bool save_all(const std::vector<Task>& tasks) override {
        ++save_calls;
        if (fail_on_save) throw StorageError("Disk full (simulated)");
        mem = tasks;
        return true;
    }
    std::vector<Task> load_all() override { return mem; }
    std::optional<Task> find_by_id(int id) override {
        for (const auto& t : mem) if (t.id == id) return t;
        return std::nullopt;
    }
};

static int failed = 0;
static int passed = 0;

#define CHECK(cond) do { \
    if (cond) { ++passed; } \
    else { ++failed; std::cerr << "FAIL: " << #cond << " at line " << __LINE__ << "\n"; } \
} while (0)

template <typename Ex>
bool throws_exception(std::function<void()> fn) {
    try { fn(); return false; }
    catch (const Ex&) { return true; }
    catch (...) { return false; }
}

int main() {
    // 1. Валидатор: пустой заголовок
    CHECK(throws_exception<ValidationError>([] { validate_title(""); }));

    // 2. Валидатор: короткий заголовок
    CHECK(throws_exception<ValidationError>([] { validate_title("ab"); }));

    // 3. Валидатор: приоритет вне диапазона
    CHECK(throws_exception<ValidationError>([] { validate_priority(99); }));
    CHECK(throws_exception<ValidationError>([] { validate_priority(0); }));

    // 4. Валидатор: дубликат тега
    CHECK(throws_exception<ValidationError>([] { validate_tags({"x", "x"}); }));

    // 5. Добавление задач: автоинкремент ID
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        auto t1 = mgr.add_task("Первая задача", 2);
        auto t2 = mgr.add_task("Вторая задача", 3);
        CHECK(t1.id == 1);
        CHECK(t2.id == 2);
    }

    // 6. complete_task меняет статус
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        auto t = mgr.add_task("Сделать", 3);
        mgr.complete_task(t.id);
        auto got = mgr.get_by_id(t.id);
        CHECK(got.has_value() && got->is_done);
    }

    // 7. complete_task(999) кидает TaskNotFoundError
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        CHECK(throws_exception<TaskNotFoundError>([&] { mgr.complete_task(999); }));
    }

    // 8. delete_task(999) кидает TaskNotFoundError
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        CHECK(throws_exception<TaskNotFoundError>([&] { mgr.delete_task(999); }));
    }

    // 9. Поиск по подстроке без учёта регистра
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        mgr.add_task("Купить Хлеб", 2);
        CHECK(mgr.search_by_title("хле").size() == 1);
    }

    // 10. Фильтр по приоритету и тегу
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        mgr.add_task("Низкий", 1, {"быт"});
        mgr.add_task("Высокий", 4, {"учёба"});
        CHECK(mgr.get_by_priority(4).size() == 1);
        CHECK(mgr.filter_by_tag("учёба").size() == 1);
    }

    // 11. Сбой записи в хранилище (через подписку на событие)
    {
        MockStorage st;
        st.fail_on_save = true;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        bus.subscribe("task_added", [&](const std::string&) { st.save_all(mgr.get_all_tasks()); });
                bus.subscribe("task_added", [&](const std::string&) {
            st.save_all(mgr.get_all_tasks());
        });
        CHECK(throws_exception<StorageError>([&] { mgr.add_task("Задача", 2); }));
    }

    // 12. Событие task_added эмитится
    {
        MockStorage st;
        EventBus bus;
        int count = 0;
        bus.subscribe("task_added", [&](const std::string&) { ++count; });
        TaskManager mgr(&st, &bus);
        mgr.add_task("Событие", 2);
        CHECK(count == 1);
    }

    // 13. undo возвращает удалённую задачу
    {
        MockStorage st;
        EventBus bus;
        TaskManager mgr(&st, &bus);
        auto t = mgr.add_task("Вернуть меня", 2);
        mgr.delete_task(t.id);
        CHECK(!mgr.get_by_id(t.id).has_value());
        CHECK(mgr.undo());
        CHECK(mgr.get_by_id(t.id).has_value());
    }

    // 14. Интеграционный тест с реальным файлом во временной папке
    {
        auto tmp = std::filesystem::temp_directory_path() / "taskflow_day7_tasks.csv";
        std::filesystem::remove(tmp);

        CsvStorage storage(tmp.string());
        EventBus bus;
        TaskManager mgr(&storage, &bus);

        auto persist = [&](const std::string&) { storage.save_all(mgr.get_all_tasks()); };
        for (const char* ev : {"task_added", "task_completed", "task_deleted", "task_restored"}) {
            bus.subscribe(ev, persist);
        }

        auto a = mgr.add_task("Купить хлеб", 2, {"быт"});
        mgr.add_task("Сделать лабу", 4, {"учёба"});
        mgr.complete_task(a.id);

        CsvStorage storage2(tmp.string());
        EventBus bus2;
        TaskManager mgr2(&storage2, &bus2);
        auto tasks = mgr2.get_all_tasks();
        CHECK(tasks.size() == 2);
        CHECK(tasks[0].title == "Купить хлеб" && tasks[0].is_done);
        CHECK(tasks[1].tags.size() == 1 && tasks[1].tags[0] == "учёба");

        std::filesystem::remove(tmp);
    }

    std::cout << "\n========== ИТОГО: passed=" << passed
              << " failed=" << failed << " ==========\n";
    return failed == 0 ? 0 : 1;
}