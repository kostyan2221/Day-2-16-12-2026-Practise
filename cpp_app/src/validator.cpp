#include "validator.hpp"
#include <set>

namespace taskflow {

ValidationResult validate_title(const std::string& title) {
    auto first = title.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) {
        return {false, "Название задачи не может быть пустым"};
    }
    std::string clean = title.substr(first);
    auto last = clean.find_last_not_of(" \t\n\r");
    clean = clean.substr(0, last + 1);
    if (clean.size() < 3) {
        return {false, "Название задачи должно содержать минимум 3 символа"};
    }
    return {true, "OK"};
}

ValidationResult validate_priority(int priority) {
    if (priority < 1 || priority > 4) {
        return {false, "Приоритет должен быть числом от 1 до 4"};
    }
    return {true, "OK"};
}

ValidationResult validate_tags(const std::vector<std::string>& tags) {
    std::set<std::string> seen;
    for (const auto& tag : tags) {
        if (tag.find_first_not_of(" \t\n\r") == std::string::npos) {
            return {false, "Тег не может быть пустым"};
        }
        if (tag.size() > 20) {
            return {false, "Тег не может быть длиннее 20 символов"};
        }
        if (!seen.insert(tag).second) {
            return {false, "Теги не должны повторяться"};
        }
    }
    return {true, "OK"};
}

ValidationResult validate_task_data(const std::string& title,
                                    int priority,
                                    const std::vector<std::string>& tags) {
    auto r = validate_title(title);
    if (!r.ok) return r;
    r = validate_priority(priority);
    if (!r.ok) return r;
    if (!tags.empty()) {
        r = validate_tags(tags);
        if (!r.ok) return r;
    }
    return {true, "OK"};
}

}  // namespace taskflow