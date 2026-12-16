#pragma once

#include <stdexcept>
#include <string>

namespace taskflow {

class TaskFlowError : public std::runtime_error {
public:
    explicit TaskFlowError(const std::string& msg) : std::runtime_error(msg) {}
};

class ValidationError : public TaskFlowError {
public:
    explicit ValidationError(const std::string& msg) : TaskFlowError(msg) {}
};

class TaskNotFoundError : public TaskFlowError {
public:
    explicit TaskNotFoundError(const std::string& msg) : TaskFlowError(msg) {}
};

class StorageError : public TaskFlowError {
public:
    explicit StorageError(const std::string& msg) : TaskFlowError(msg) {}
};

}  // namespace taskflow
