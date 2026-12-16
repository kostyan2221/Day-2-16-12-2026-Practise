#pragma once

#include <optional>
#include <set>
#include <string>
#include <unordered_map>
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
    TaskManager(IStorage* storage, EventBus* bus, bool auto_save = true);

    Task add_task(const std::string& title, int priority,
                  const std::vector<std::string>& tags = {});
    void complete_task(int task_id);
    void delete_task(int task_id);
    bool undo();

    void flush();
    void set_auto_save(bool v) { auto_save_ = v; }

    std::vector<Task> get_all_tasks() const;
    std::vector<Task> get_by_priority(int priority) const;
    std::optional<Task> get_by_id(int task_id) const;
    std::vector<Task> search_by_title(const std::string& query) const;
    std::vector<Task> filter_by_tag(const std::string& tag) const;
    Stats get_stats() const;

private:
    struct Snapshot {
        std::string action;
        std::vector<Task> tasks;
        int next_id;
    };

    void push_snapshot(const std::string& action);
    void rebuild_tag_index();

    IStorage* storage_;
    EventBus* bus_;
    bool auto_save_;
    std::unordered_map<int, Task> tasks_;
    std::unordered_map<std::string, std::set<int>> tag_index_;
    int next_id_ = 1;
    std::vector<Snapshot> history_;
};

}  // namespace taskflow
