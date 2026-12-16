#pragma once

#include <string>

namespace taskflow {

class Logger {
public:
    explicit Logger(const std::string& path = "logs/taskflow.log");
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

private:
    void write(const std::string& level, const std::string& message);
    void rotate_if_needed();

    std::string path_;
};

}  // namespace taskflow
