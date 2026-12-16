#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "contracts.hpp"
#include "logger.hpp"
#include "models.hpp"

namespace taskflow {

struct Stats {
    int total = 0;
    int done = 0;
    int remaining = 0;
};

class TaskManager {
public:
    explicit TaskManager(Logger* logger = nullptr, IStorage* storage = nullptr);

    Task add_task(const std::string& title, int priority,
                  const std::vector<std::string>& tags = {});
    void complete_task(int task_id);
    void delete_task(int task_id);

    std::vector<Task> get_all_tasks() const;
    std::vector<Task> get_by_priority(int priority) const;
    std::optional<Task> get_by_id(int task_id) const;
    std::vector<Task> search_by_title(const std::string& query) const;
    Stats get_stats() const;

private:
    void save();

    std::map<int, Task> tasks_;
    int next_id_ = 1;
    Logger* logger_;
    IStorage* storage_;
};

}  // namespace taskflow
