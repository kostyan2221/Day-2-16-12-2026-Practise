#include "manager.hpp"

#include <algorithm>

#include "exceptions.hpp"
#include "validator.hpp"

namespace taskflow {

namespace {
std::string to_lower(std::string s) {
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
                if (n <= 0x9F) {
                    out.push_back(static_cast<char>(0xD0));
                    out.push_back(static_cast<char>(n + 0x20));
                } else {
                    out.push_back(static_cast<char>(0xD1));
                    out.push_back(static_cast<char>(n - 0x20));
                }
                i += 2;
            } else if (n == 0x81) {
                out.push_back(static_cast<char>(0xD1));
                out.push_back(static_cast<char>(0x91));
                i += 2;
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

TaskManager::TaskManager(IStorage* storage, EventBus* bus, bool auto_save)
    : storage_(storage), bus_(bus), auto_save_(auto_save) {
    if (storage_) {
        for (const auto& t : storage_->load_all()) tasks_[t.id] = t;
    }
    int max_id = 0;
    for (const auto& [id, _] : tasks_) max_id = std::max(max_id, id);
    next_id_ = max_id + 1;
    rebuild_tag_index();
}

void TaskManager::rebuild_tag_index() {
    tag_index_.clear();
    for (const auto& [id, t] : tasks_) {
        for (const auto& tag : t.tags) tag_index_[tag].insert(id);
    }
}

void TaskManager::flush() {
    if (!storage_) return;
    std::vector<Task> all;
    all.reserve(tasks_.size());
    for (const auto& [id, t] : tasks_) all.push_back(t);
    storage_->save_all(all);
}

void TaskManager::push_snapshot(const std::string& action) {
    history_.push_back(Snapshot{action, get_all_tasks(), next_id_});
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
    for (const auto& tag : tags) tag_index_[tag].insert(t.id);
    if (bus_) bus_->emit("task_added", task_payload(t));
    if (auto_save_) flush();
    return t;
}

void TaskManager::complete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end())
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    push_snapshot("complete");
    it->second.is_done = true;
    it->second.status = Status::DONE;
    if (bus_) bus_->emit("task_completed", task_payload(it->second));
    if (auto_save_) flush();
}

void TaskManager::delete_task(int task_id) {
    auto it = tasks_.find(task_id);
    if (it == tasks_.end())
        throw TaskNotFoundError("Задача с id=" + std::to_string(task_id) + " не найдена");
    push_snapshot("delete");
    Task removed = it->second;
    tasks_.erase(it);
    for (const auto& tag : removed.tags) {
        auto ti = tag_index_.find(tag);
        if (ti != tag_index_.end()) ti->second.erase(task_id);
    }
    if (bus_) bus_->emit("task_deleted", task_payload(removed));
    if (auto_save_) flush();
}

bool TaskManager::undo() {
    if (history_.empty()) return false;
    Snapshot snap = std::move(history_.back());
    history_.pop_back();
    tasks_.clear();
    for (const auto& t : snap.tasks) tasks_[t.id] = t;
    next_id_ = snap.next_id;
    rebuild_tag_index();
    if (bus_) bus_->emit("task_restored", "undo:" + snap.action);
    if (auto_save_) flush();
    return true;
}

std::vector<Task> TaskManager::get_all_tasks() const {
    std::vector<Task> out;
    out.reserve(tasks_.size());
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
    auto it = tag_index_.find(tag);
    if (it == tag_index_.end()) return out;
    for (int id : it->second) {
        auto tit = tasks_.find(id);
        if (tit != tasks_.end()) out.push_back(tit->second);
    }
    return out;
}

Stats TaskManager::get_stats() const {
    Stats s;
    s.total = static_cast<int>(tasks_.size());
    for (const auto& [id, t] : tasks_) if (t.is_done) ++s.done;
    s.remaining = s.total - s.done;
    return s;
}

}  // namespace taskflow
