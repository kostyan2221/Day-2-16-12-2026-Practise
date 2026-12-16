#include "stubs.hpp"

namespace taskflow {

bool InMemoryStorageStub::save_all(const std::vector<Task>& tasks) {
    tasks_ = tasks;
    return true;
}

std::vector<Task> InMemoryStorageStub::load_all() {
    return tasks_;
}

std::optional<Task> InMemoryStorageStub::find_by_id(int task_id) {
    for (const auto& task : tasks_) {
        if (task.id == task_id) return task;
    }
    return std::nullopt;
}

TaskManagerStub::TaskManagerStub(IStorage& storage) : storage_(storage) {}

Task TaskManagerStub::create_task(const std::string& title,
                                  Priority priority,
                                  const std::vector<std::string>& tags) {
    Task t;
    t.id = 1;
    t.title = title;
    t.priority = priority;
    t.tags = tags;
    return t;
}

std::optional<Task> TaskManagerStub::get_task(int task_id) {
    return storage_.find_by_id(task_id);
}

std::vector<Task> TaskManagerStub::list_tasks() {
    return storage_.load_all();
}

std::optional<Task> TaskManagerStub::update_task(
    int task_id,
    const std::optional<std::string>& title,
    const std::optional<Priority>& priority,
    const std::optional<bool>& is_done,
    const std::optional<std::vector<std::string>>& tags) {
    (void)title; (void)priority; (void)is_done; (void)tags;
    return storage_.find_by_id(task_id);
}

bool TaskManagerStub::delete_task(int task_id) {
    (void)task_id;
    return false;
}

std::vector<Task> TaskManagerStub::filter_by_priority(Priority priority) {
    (void)priority;
    return {};
}

std::vector<Task> TaskManagerStub::filter_by_status(bool is_done) {
    (void)is_done;
    return {};
}

std::vector<Task> TaskManagerStub::filter_by_tag(const std::string& tag) {
    (void)tag;
    return {};
}

}  // namespace taskflow