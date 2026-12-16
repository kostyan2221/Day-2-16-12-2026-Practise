#include "manager.hpp"

#include <algorithm>
#include <cctype>

#include "exceptions.hpp"
#include "validator.hpp"

namespace taskflow {

namespace {
std::string to_lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}
}  // namespace

TaskManager::TaskManager(Logger* logger) : logger_(logger) {}

Task TaskManager::add_task(const std::string& title, int priority,
                           const std::vector<std::string>& tags) {
    try {
        validate_task_data(title, priority, tags);
    } catch (const std::exception& e) {
        if (logger_) logger_->warning(std::string("Отклонено добавление: ") + e.what());
        throw;
    }

    Task t;
    t.id = next_id_++;
    t.title = title;
    t.priority = static_cast<Priority>(priority);
    t.tags = tags;
    tasks_[t.id] = t;
    if (logger_) logger_->info("Создана задача id=" + std::to_string(t.id));
    return t;
}

void TaskManager::complete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) {
        if (logger_) logger_->warning("Не найдена задача id=" + std::to_string(task_id));
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    }
    it->second.is_done = true;
    it->second.status = Status::DONE;
    if (logger_) logger_->info("Задача id=" + std::to_string(task_id) + " выполнена");
}

void TaskManager::delete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) {
        if (logger_) logger_->warning("Не найдена задача id=" + std::to_string(task_id));
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    }
    tasks_.erase(it);
    if (logger_) logger_->info("Задача id=" + std::to_string(task_id) + " удалена");
}

std::vector<Task> TaskManager::get_all_tasks() const {
    std::vector<Task> out;
    for (const auto& [id, t] : tasks_) out.push_back(t);
    return out;
}

std::vector<Task> TaskManager::get_by_priority(int priority) const {
    std::vector<Task> out;
    for (const auto& [id, t] : tasks_) {
        if (static_cast<int>(t.priority) == priority) out.push_back(t);
    }
    return out;
}

std::optional<Task> TaskManager::get_by_id(int task_id) const {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) return std::nullopt;
    return it->second;
}

std::vector<Task> TaskManager::search_by_title(const std::string& query) const {
    std::vector<Task> out;
    std::string q = to_lower(query);
    for (const auto& [id, t] : tasks_) {
        if (to_lower(t.title).find(q) != std::string::npos) out.push_back(t);
    }
    return out;
}

Stats TaskManager::get_stats() const {
    Stats s;
    s.total = static_cast<int>(tasks_.size());
    for (const auto& [id, t] : tasks_) {
        if (t.is_done) ++s.done;
    }
    s.remaining = s.total - s.done;
    return s;
}

}  // namespace taskflow
