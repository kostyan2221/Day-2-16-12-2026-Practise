#pragma once

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "contracts.hpp"
#include "events.hpp"
#include "models.hpp"

namespace taskflow {

struct Stats {
    int total = 0;
    int done = 0;
    int remaining = 0;
};

class TaskManager {
public:
    TaskManager(IStorage* storage, EventBus* bus);

    Task add_task(const std::string& title, int priority,
                  const std::vector<std::string>& tags = {});
    void complete_task(int task_id);
    void delete_task(int task_id);
    bool undo();

    std::vector<Task> get_all_tasks() const;
    std::vector<Task> get_by_priority(int priority) const;
    std::optional<Task> get_by_id(int task_id) const;
    std::vector<Task> search_by_title(const std::string& query) const;
    std::vector<Task> filter_by_tag(const std::string& tag) const;
    Stats get_stats() const;

    void restore_state(const std::vector<Task>& tasks, int next_id);

private:
    struct Snapshot {
        std::string action;
        std::vector<Task> tasks;
        int next_id;
    };

    void push_snapshot(const std::string& action);

    IStorage* storage_;
    EventBus* bus_;
    std::map<int, Task> tasks_;
    int next_id_ = 1;
    std::vector<Snapshot> history_;
};

}  // namespace taskflow
