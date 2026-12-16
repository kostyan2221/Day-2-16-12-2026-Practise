#pragma once

#include <string>
#include <vector>

#include "manager.hpp"

namespace taskflow {

class CLIController {
public:
    explicit CLIController(TaskManager& manager);
    void run();

private:
    static std::vector<std::string> split(const std::string& line);
    static std::string format_task(const Task& t);
    std::string format_table(const std::vector<Task>& tasks) const;

    void cmd_add(const std::vector<std::string>& args);
    void cmd_list(const std::vector<std::string>& args);
    void cmd_done(const std::vector<std::string>& args);
    void cmd_del(const std::vector<std::string>& args);
    void cmd_stats(const std::vector<std::string>& args);
    void cmd_filter(const std::vector<std::string>& args);
    void cmd_undo(const std::vector<std::string>& args);

    TaskManager& manager_;
};

}  // namespace taskflow
