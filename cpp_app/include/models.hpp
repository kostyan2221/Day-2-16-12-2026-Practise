#pragma once

#include <string>
#include <vector>

namespace taskflow {

enum class Priority {
    LOW = 1,
    MEDIUM = 2,
    HIGH = 3,
    CRITICAL = 4
};

enum class Status {
    TODO = 0,
    IN_PROGRESS = 1,
    DONE = 2
};

struct Task {
    int id = 0;
    std::string title;
    Priority priority = Priority::MEDIUM;
    bool is_done = false;
    Status status = Status::TODO;
    std::vector<std::string> tags;
};

}  // namespace taskflow