#include "config.hpp"

namespace taskflow {

std::string get_banner() {
    return APP_NAME + " v" + VERSION + " — Модульный трекер задач";
}

bool is_valid_priority(int level) {
    for (const auto& [name, value] : PRIORITY_LEVELS) {
        if (value == level) return true;
    }
    return false;
}

int get_priority_by_name(const std::string& name) {
    auto it = PRIORITY_LEVELS.find(name);
    return (it != PRIORITY_LEVELS.end()) ? it->second : -1;
}

}  // namespace taskflow