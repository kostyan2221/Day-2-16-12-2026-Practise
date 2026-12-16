#include "manager.hpp"

#include <algorithm>
#include <cctype>

#include "exceptions.hpp"
#include "validator.hpp"

namespace taskflow {

namespace {
std::string to_lower(std::string s) {
    // Побайтовое понижение регистра для UTF-8 (кириллица + латиница)
    std::string out;
    out.reserve(s.size());
    std::size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c >= 'A' && c <= 'Z') {
            out.push_back(static_cast<char>(c - 'A' + 'a'));
            ++i;
        } else if (c == 0xD0 && i + 1 < s.size()) {
            unsigned char n = static_cast<unsigned char>(s[i + 1]);
            if (n >= 0x90 && n <= 0xAF) {
                // А-Я (D0 90..AF) -> а-я (D0 B0..BF и D1 80..8F)
                if (n <= 0x9F) {
                    out.push_back(static_cast<char>(0xD0));
                    out.push_back(static_cast<char>(n + 0x20)); // А-П -> а-п
                } else {
                    out.push_back(static_cast<char>(0xD1));
                    out.push_back(static_cast<char>(n - 0x20)); // Р-Я -> р-я
                }
                ++i;
                i += 1;
            } else if (n == 0x81) {
                // Ё (D0 81) -> ё (D1 91)
                out.push_back(static_cast<char>(0xD1));
                out.push_back(static_cast<char>(0x91));
                ++i;
                i += 1;
            } else {
                out.push_back(static_cast<char>(c));
                ++i;
            }
        } else {
            out.push_back(static_cast<char>(c));
            ++i;
        }
    }
    return out;
}

std::string task_payload(const Task& t) {
    return "id=" + std::to_string(t.id) + " title=" + t.title;
}
}  // namespace

TaskManager::TaskManager(IStorage* storage, EventBus* bus)
    : storage_(storage), bus_(bus) {
    if (storage_) {
        for (const auto& t : storage_->load_all()) tasks_[t.id] = t;
    }
    int max_id = 0;
    for (const auto& [id, _] : tasks_) max_id = std::max(max_id, id);
    next_id_ = max_id + 1;
}

void TaskManager::push_snapshot(const std::string& action) {
    Snapshot s{action, get_all_tasks(), next_id_};
    history_.push_back(std::move(s));
}

Task TaskManager::add_task(const std::string& title, int priority,
                           const std::vector<std::string>& tags) {
    validate_task_data(title, priority, tags);
    push_snapshot("add");
    Task t;
    t.id = next_id_++;
    t.title = title;
    t.priority = static_cast<Priority>(priority);
    t.tags = tags;
    tasks_[t.id] = t;
    if (bus_) bus_->emit("task_added", task_payload(t));
    return t;
}

void TaskManager::complete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) {
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    }
    push_snapshot("complete");
    it->second.is_done = true;
    it->second.status = Status::DONE;
    if (bus_) bus_->emit("task_completed", task_payload(it->second));
}

void TaskManager::delete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end()) {
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    }
    push_snapshot("delete");
    Task removed = it->second;
    tasks_.erase(it);
    if (bus_) bus_->emit("task_deleted", task_payload(removed));
}

bool TaskManager::undo() {
    if (history_.empty()) return false;
    Snapshot snap = std::move(history_.back());
    history_.pop_back();
    tasks_.clear();
    for (const auto& t : snap.tasks) tasks_[t.id] = t;
    next_id_ = snap.next_id;
    if (bus_) bus_->emit("task_restored", "undo:" + snap.action);
    return true;
}

void TaskManager::restore_state(const std::vector<Task>& tasks, int next_id) {
    tasks_.clear();
    for (const auto& t : tasks) tasks_[t.id] = t;
    next_id_ = next_id;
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

std::vector<Task> TaskManager::filter_by_tag(const std::string& tag) const {
    std::vector<Task> out;
    for (const auto& [id, t] : tasks_) {
        if (std::find(t.tags.begin(), t.tags.end(), tag) != t.tags.end())
            out.push_back(t);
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
