#pragma once

#include <optional>
#include <string>
#include <vector>
#include "models.hpp"

namespace taskflow {

class IStorage {
public:
    virtual ~IStorage() = default;
    virtual bool save_all(const std::vector<Task>& tasks) = 0;
    virtual std::vector<Task> load_all() = 0;
    virtual std::optional<Task> find_by_id(int task_id) = 0;
};

class ITaskManager {
public:
    virtual ~ITaskManager() = default;

    virtual Task create_task(const std::string& title,
                             Priority priority,
                             const std::vector<std::string>& tags) = 0;
    virtual std::optional<Task> get_task(int task_id) = 0;
    virtual std::vector<Task> list_tasks() = 0;

    virtual std::optional<Task> update_task(
        int task_id,
        const std::optional<std::string>& title,
        const std::optional<Priority>& priority,
        const std::optional<bool>& is_done,
        const std::optional<std::vector<std::string>>& tags) = 0;

    virtual bool delete_task(int task_id) = 0;
    virtual std::vector<Task> filter_by_priority(Priority priority) = 0;
    virtual std::vector<Task> filter_by_status(bool is_done) = 0;
    virtual std::vector<Task> filter_by_tag(const std::string& tag) = 0;
};

}  // namespace taskflow