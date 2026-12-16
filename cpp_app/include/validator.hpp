#pragma once

#include <string>
#include <vector>

namespace taskflow {

struct ValidationResult {
    bool ok;
    std::string message;
};

ValidationResult validate_title(const std::string& title);
ValidationResult validate_priority(int priority);
ValidationResult validate_tags(const std::vector<std::string>& tags);
ValidationResult validate_task_data(const std::string& title,
                                    int priority,
                                    const std::vector<std::string>& tags = {});

}  // namespace taskflow