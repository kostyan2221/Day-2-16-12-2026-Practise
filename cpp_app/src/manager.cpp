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

TaskManager::TaskManager(Logger* logger, IStorage* storage)
    : logger_(logger), storage_(storage) {
    if (storage_) {
        auto loaded = storage_->load_all();
        for (const auto& t : loaded) tasks_[t.id] = t;
        int max_id = 0;
        for (const auto& [id, t] : tasks_) max_id = std::max(max_id, id);
        next_id_ = max_id + 1;
    }
}

void TaskManager::save() {
    if (!storage_) return;
    std::vector<Task> all;
    all.reserve(tasks_.size());
    for (const auto& [id, t] : tasks_) all.push_back(t);
    storage_->save_all(all);
}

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
    save();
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
    save();
    if (logger_) logger_->info("Задача id=" + std::to_string(task_id) + " выполнена");
}

void TaskManager::delete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) {
        if (logger_) logger_->warning("Не найдена задача id=" + std::to_string(task_id));
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    }
    tasks_.erase(it);
    save();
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
