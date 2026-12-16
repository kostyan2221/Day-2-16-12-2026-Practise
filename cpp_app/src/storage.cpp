#include "storage.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

#include "exceptions.hpp"

namespace taskflow {

namespace fs = std::filesystem;

CsvStorage::CsvStorage(const std::string& filepath) : filepath_(filepath) {
    fs::path p(filepath_);
    if (p.has_parent_path()) {
        fs::create_directories(p.parent_path());
    }
}

std::string CsvStorage::escape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == ';') out += "\\;";
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return out;
}

std::string CsvStorage::unescape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char n = s[++i];
            if (n == 'n') out += '\n';
            else out += n;
        } else {
            out += s[i];
        }
    }
    return out;
}

bool CsvStorage::save_all(const std::vector<Task>& tasks) {
    try {
        if (fs::exists(filepath_)) {
            std::string backup = filepath_;
            auto dot = backup.find_last_of('.');
            if (dot != std::string::npos) backup = backup.substr(0, dot);
            backup += ".bak";
            std::error_code ec;
            fs::copy_file(filepath_, backup, fs::copy_options::overwrite_existing, ec);
        }

        std::ofstream out(filepath_);
        if (!out.is_open()) {
            throw StorageError("Не удалось открыть файл для записи: " + filepath_);
        }

        for (const auto& t : tasks) {
            out << t.id << ';'
                << escape(t.title) << ';'
                << static_cast<int>(t.priority) << ';'
                << (t.is_done ? 1 : 0) << ';'
                << static_cast<int>(t.status) << ';';
            for (std::size_t i = 0; i < t.tags.size(); ++i) {
                if (i) out << ',';
                out << escape(t.tags[i]);
            }
            out << '\n';
        }
        return true;
    } catch (const StorageError&) {
        throw;
    } catch (const std::exception& e) {
        throw StorageError(std::string("Ошибка записи: ") + e.what());
    }
}

std::vector<Task> CsvStorage::load_all() {
    std::vector<Task> result;
    if (!fs::exists(filepath_)) {
        return result;
    }

    std::ifstream in(filepath_);
    if (!in.is_open()) {
        throw StorageError("Не удалось открыть файл для чтения: " + filepath_);
    }

    std::string line;
    int line_no = 0;
    while (std::getline(in, line)) {
        ++line_no;
        if (line.empty()) continue;

        std::vector<std::string> parts;
        std::string cur;
        for (std::size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '\\' && i + 1 < line.size()) {
                cur += line[i];
                cur += line[++i];
            } else if (line[i] == ';') {
                parts.push_back(cur);
                cur.clear();
            } else {
                cur += line[i];
            }
        }
        parts.push_back(cur);

        if (parts.size() < 5) {
            throw StorageError("Повреждённая строка CSV #" + std::to_string(line_no));
        }

        try {
            Task t;
            t.id = std::stoi(parts[0]);
            t.title = unescape(parts[1]);
            int pr = std::stoi(parts[2]);
            if (pr < 1 || pr > 4) throw std::out_of_range("priority");
            t.priority = static_cast<Priority>(pr);
            t.is_done = (parts[3] == "1");
            int st = std::stoi(parts[4]);
            t.status = static_cast<Status>(st);

            if (parts.size() >= 6 && !parts[5].empty()) {
                std::string tags_str = parts[5];
                std::string cur_tag;
                for (std::size_t i = 0; i < tags_str.size(); ++i) {
                    if (tags_str[i] == '\\' && i + 1 < tags_str.size()) {
                        cur_tag += tags_str[i];
                        cur_tag += tags_str[++i];
                    } else if (tags_str[i] == ',') {
                        if (!cur_tag.empty()) t.tags.push_back(unescape(cur_tag));
                        cur_tag.clear();
                    } else {
                        cur_tag += tags_str[i];
                    }
                }
                if (!cur_tag.empty()) t.tags.push_back(unescape(cur_tag));
            }
            result.push_back(t);
        } catch (const std::exception& e) {
            throw StorageError("Ошибка разбора строки #" + std::to_string(line_no) + ": " + e.what());
        }
    }
    return result;
}

std::optional<Task> CsvStorage::find_by_id(int task_id) {
    for (const auto& t : load_all()) {
        if (t.id == task_id) return t;
    }
    return std::nullopt;
}

}  // namespace taskflow
