#pragma once

#include <string>
#include <vector>

#include "contracts.hpp"

namespace taskflow {

class CsvStorage : public IStorage {
public:
    explicit CsvStorage(const std::string& filepath = "data/tasks.csv");

    bool save_all(const std::vector<Task>& tasks) override;
    std::vector<Task> load_all() override;
    std::optional<Task> find_by_id(int task_id) override;

private:
    std::string filepath_;

    static std::string escape(const std::string& s);
    static std::string unescape(const std::string& s);
};

}  // namespace taskflow
