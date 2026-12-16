#include "events.hpp"

namespace taskflow {

void EventBus::subscribe(const std::string& event, EventCallback cb) {
    subs_[event].push_back(std::move(cb));
}

void EventBus::emit(const std::string& event, const std::string& payload) {
    auto it = subs_.find(event);
    if (it == subs_.end()) return;
    for (auto& cb : it->second) cb(payload);
}

}  // namespace taskflow
