#include "logger.hpp"

#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace taskflow {

namespace fs = std::filesystem;

namespace {
constexpr std::uintmax_t MAX_LOG_BYTES = 50 * 1024;  // 50 КБ
}

Logger::Logger(const std::string& path) : path_(path) {
    fs::path p(path_);
    if (p.has_parent_path()) {
        fs::create_directories(p.parent_path());
    }
    if (!fs::exists(p)) {
        std::ofstream f(p);
    }
}

void Logger::rotate_if_needed() {
    std::error_code ec;
    auto sz = fs::file_size(path_, ec);
    if (!ec && sz > MAX_LOG_BYTES) {
        std::string backup = path_ + ".1";
        fs::remove(backup, ec);
        fs::rename(path_, backup, ec);
        std::ofstream f(path_);
    }
}

void Logger::write(const std::string& level, const std::string& message) {
    rotate_if_needed();
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S")
        << " | " << std::left << std::setw(7) << level
        << " | " << message << "\n";

    std::ofstream f(path_, std::ios::app);
    f << oss.str();
}

void Logger::info(const std::string& message) { write("INFO", message); }
void Logger::warning(const std::string& message) { write("WARNING", message); }
void Logger::error(const std::string& message) { write("ERROR", message); }

}  // namespace taskflow
