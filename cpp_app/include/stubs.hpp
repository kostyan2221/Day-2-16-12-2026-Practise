#pragma once

#include <vector>
#include "contracts.hpp"

namespace taskflow {

class InMemoryStorageStub : public IStorage {
public:
    bool save_all(const std::vector<Task>& tasks) override;
    std::vector<Task> load_all() override;
    std::optional<Task> find_by_id(int task_id) override;

private:
    std::vector<Task> tasks_;
};

class TaskManagerStub : public ITaskManager {
public:
    explicit TaskManagerStub(IStorage& storage);

    Task create_task(const std::string& title,
                     Priority priority,
                     const std::vector<std::string>& tags) override;
    std::optional<Task> get_task(int task_id) override;
    std::vector<Task> list_tasks() override;
    std::optional<Task> update_task(
        int task_id,
        const std::optional<std::string>& title,
        const std::optional<Priority>& priority,
        const std::optional<bool>& is_done,
        const std::optional<std::vector<std::string>>& tags) override;
    bool delete_task(int task_id) override;
    std::vector<Task> filter_by_priority(Priority priority) override;
    std::vector<Task> filter_by_status(bool is_done) override;
    std::vector<Task> filter_by_tag(const std::string& tag) override;

private:
    IStorage& storage_;
};

}  // namespace taskflow