#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

namespace taskflow {

using EventCallback = std::function<void(const std::string&)>;

class EventBus {
public:
    void subscribe(const std::string& event, EventCallback cb);
    void emit(const std::string& event, const std::string& payload);

private:
    std::map<std::string, std::vector<EventCallback>> subs_;
};

}  // namespace taskflow
