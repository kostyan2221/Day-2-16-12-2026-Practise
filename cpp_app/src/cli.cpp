#include "cli.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

#include "exceptions.hpp"

namespace taskflow {

namespace {
int to_int(const std::string& s) {
    std::size_t pos = 0;
    int v = std::stoi(s, &pos);
    if (pos != s.size()) throw std::invalid_argument("not a number");
    return v;
}
std::vector<std::string> split_csv(const std::string& s) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == ',') {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
        } else if (c != ' ' && c != '\t') {
            cur += c;
        }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}
}  // namespace

CLIController::CLIController(TaskManager& manager) : manager_(manager) {}

std::vector<std::string> CLIController::split(const std::string& line) {
    std::vector<std::string> out;
    std::istringstream iss(line);
    std::string w;
    while (iss >> w) out.push_back(w);
    return out;
}

std::string CLIController::format_task(const Task& t) {
    std::ostringstream oss;
    oss << "[" << (t.is_done ? "x" : " ") << "] #" << t.id
        << " " << t.title << " priority=" << static_cast<int>(t.priority)
        << " tags=";
    if (t.tags.empty()) oss << "-";
    else {
        for (std::size_t i = 0; i < t.tags.size(); ++i) {
            if (i) oss << ",";
            oss << t.tags[i];
        }
    }
    return oss.str();
}

std::string CLIController::format_table(const std::vector<Task>& tasks) const {
    if (tasks.empty()) return "  (нет задач)";
    std::string out;
    for (const auto& t : tasks) out += "  " + format_task(t) + "\n";
    return out;
}

void CLIController::cmd_add(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Использование: add <title> <priority 1..4> [tag1,tag2]\n";
        return;
    }
    try {
        int pr = to_int(args[1]);
        std::vector<std::string> tags;
        if (args.size() >= 3) tags = split_csv(args[2]);
        Task t = manager_.add_task(args[0], pr, tags);
        std::cout << "Добавлено: " << format_task(t) << "\n";
    } catch (const std::invalid_argument&) {
        std::cout << "Ошибка: приоритет должен быть числом\n";
    }
}

void CLIController::cmd_list(const std::vector<std::string>&) {
    std::cout << format_table(manager_.get_all_tasks());
}

void CLIController::cmd_done(const std::vector<std::string>& args) {
    if (args.empty()) { std::cout << "Использование: done <id>\n"; return; }
    try {
        int id = to_int(args[0]);
        manager_.complete_task(id);
        std::cout << "Задача #" << id << " выполнена\n";
    } catch (const std::invalid_argument&) {
        std::cout << "Ошибка: id должен быть числом\n";
    }
}

void CLIController::cmd_del(const std::vector<std::string>& args) {
    if (args.empty()) { std::cout << "Использование: del <id>\n"; return; }
    try {
        int id = to_int(args[0]);
        manager_.delete_task(id);
        std::cout << "Задача #" << id << " удалена\n";
    } catch (const std::invalid_argument&) {
        std::cout << "Ошибка: id должен быть числом\n";
    }
}

void CLIController::cmd_stats(const std::vector<std::string>&) {
    Stats s = manager_.get_stats();
    std::cout << "Всего: " << s.total << " | Выполнено: " << s.done
              << " | Осталось: " << s.remaining << "\n";
}

void CLIController::cmd_filter(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Использование: filter priority <1..4> | filter tag <tag>\n";
        return;
    }
    if (args[0] == "priority" && args.size() >= 2) {
        try {
            int pr = to_int(args[1]);
            std::cout << format_table(manager_.get_by_priority(pr));
        } catch (const std::invalid_argument&) {
            std::cout << "Ошибка: приоритет должен быть числом\n";
        }
    } else if (args[0] == "tag" && args.size() >= 2) {
        std::cout << format_table(manager_.filter_by_tag(args[1]));
    } else {
        std::cout << "Неизвестный фильтр\n";
    }
}

void CLIController::cmd_undo(const std::vector<std::string>&) {
    if (manager_.undo()) std::cout << "Последнее действие отменено\n";
    else std::cout << "Нечего отменять\n";
}

void CLIController::run() {
    std::cout << "TaskFlow CLI. Введите 'help' для списка команд.\n";
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        auto parts = split(line);
        if (parts.empty()) continue;
        std::string cmd = parts[0];
        std::vector<std::string> args(parts.begin() + 1, parts.end());
        try {
            if (cmd == "exit" || cmd == "quit") {
                std::cout << "Пока!\n";
                break;
            } else if (cmd == "help") {
                std::cout << "Команды: add, list, done, del, stats, filter, undo, exit\n";
            } else if (cmd == "add") cmd_add(args);
            else if (cmd == "list") cmd_list(args);
            else if (cmd == "done") cmd_done(args);
            else if (cmd == "del") cmd_del(args);
            else if (cmd == "stats") cmd_stats(args);
            else if (cmd == "filter") cmd_filter(args);
            else if (cmd == "undo") cmd_undo(args);
            else std::cout << "Неизвестная команда: " << cmd << "\n";
        } catch (const TaskFlowError& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "Неожиданная ошибка: " << e.what() << "\n";
        }
    }
}

}  // namespace taskflow
