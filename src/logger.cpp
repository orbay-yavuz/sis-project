#include "sis/logger.hpp"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace sis {

namespace {
std::string timestamp() {
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm tm{};
    gmtime_r(&now, &tm);
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
    return out.str();
}
}  // namespace

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

void Logger::initFromEnv() {
    const char* path = std::getenv("SIS_LOG_FILE");
    if (path != nullptr && *path != '\0') {
        file_.open(path, std::ios::app);
        if (!file_) {
            std::cerr << "warning: cannot open log file " << path << "\n";
        }
    }
}

void Logger::info(const std::string& message) { write("INFO", message); }

void Logger::error(const std::string& message) {
    std::cerr << "Error: " << message << "\n";
    write("ERROR", message);
}

void Logger::write(const char* level, const std::string& message) {
    if (file_) {
        file_ << timestamp() << " [" << level << "] " << message << "\n";
        file_.flush();
    }
}

}  // namespace sis
