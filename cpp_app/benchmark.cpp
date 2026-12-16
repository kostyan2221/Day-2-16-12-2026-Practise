#include <chrono>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "events.hpp"
#include "manager.hpp"

using namespace taskflow;

class SlowDiskStorage : public IStorage {
public:
    bool save_all(const std::vector<Task>& tasks) override {
        std::ofstream out("tmp_bench.csv");
        for (const auto& t : tasks) {
            out << t.id << ';' << t.title << '\n';
        }
        return true;
    }
    std::vector<Task> load_all() override { return {}; }
    std::optional<Task> find_by_id(int) override { return std::nullopt; }
};

double run(bool optimized, int n = 2000) {
    SlowDiskStorage storage;
    EventBus bus;
    TaskManager mgr(&storage, &bus, !optimized);

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 1; i <= n; ++i) {
        mgr.add_task("Task #" + std::to_string(i), (i % 4) + 1, {"bulk"});
    }
    for (int i = 1; i <= n / 2; ++i) {
        (void)mgr.get_by_id(i);
    }
    for (int i = 1; i <= n / 2; i += 2) {
        mgr.complete_task(i);
    }
    if (optimized) mgr.flush();

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double>(end - start).count();
}

int main() {
    std::cout << "=== C++ benchmark ===\n";
    double before = run(false);
    std::cout << "DO:    " << before << " s\n";
    double after = run(true);
    std::cout << "POSLE: " << after << " s\n";
    std::cout << "Uskorenie: x" << (before / after) << "\n";
    return 0;
}
