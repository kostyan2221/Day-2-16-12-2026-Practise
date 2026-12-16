#include "validator.hpp"

#include <set>

#include "exceptions.hpp"

namespace taskflow {

void validate_title(const std::string& title) {
    auto first = title.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) {
        throw ValidationError("Название задачи не может быть пустым");
    }
    std::string clean = title.substr(first);
    auto last = clean.find_last_not_of(" \t\n\r");
    clean = clean.substr(0, last + 1);
    if (clean.size() < 3) {
        throw ValidationError("Название задачи должно содержать минимум 3 символа");
    }
}

void validate_priority(int priority) {
    if (priority < 1 || priority > 4) {
        throw ValidationError("Приоритет должен быть числом от 1 до 4");
    }
}

void validate_tags(const std::vector<std::string>& tags) {
    std::set<std::string> seen;
    for (const auto& tag : tags) {
        if (tag.find_first_not_of(" \t\n\r") == std::string::npos) {
            throw ValidationError("Тег не может быть пустым");
        }
        if (tag.size() > 20) {
            throw ValidationError("Тег не может быть длиннее 20 символов");
        }
        if (!seen.insert(tag).second) {
            throw ValidationError("Теги не должны повторяться");
        }
    }
}

void validate_task_data(const std::string& title, int priority,
                        const std::vector<std::string>& tags) {
    validate_title(title);
    validate_priority(priority);
    if (!tags.empty()) validate_tags(tags);
}

}  // namespace taskflow
