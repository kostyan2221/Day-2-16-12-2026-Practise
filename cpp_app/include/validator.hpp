#pragma once

#include <string>
#include <vector>

namespace taskflow {

void validate_title(const std::string& title);
void validate_priority(int priority);
void validate_tags(const std::vector<std::string>& tags);
void validate_task_data(const std::string& title, int priority,
                        const std::vector<std::string>& tags = {});

}  // namespace taskflow
