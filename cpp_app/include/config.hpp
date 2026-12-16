#pragma once

#include <string>
#include <map>

namespace taskflow {

const std::string APP_NAME = "TaskFlow CLI";
const std::string VERSION = "0.1.0";

const std::map<std::string, int> PRIORITY_LEVELS = {
    {"LOW", 1},
    {"MEDIUM", 2},
    {"HIGH", 3},
    {"CRITICAL", 4},
};

std::string get_banner();
bool is_valid_priority(int level);
int get_priority_by_name(const std::string& name);  // -1 если нет

}  // namespace taskflow