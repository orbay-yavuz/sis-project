#pragma once

#include <fstream>
#include <string>

namespace sis {

// Minimal logger: every message goes to the log file (if configured),
// errors are also printed to stderr.
class Logger {
public:
    static Logger& instance();

    // Opens the log file given by the SIS_LOG_FILE environment variable, if set.
    void initFromEnv();

    void info(const std::string& message);
    void error(const std::string& message);

private:
    Logger() = default;
    void write(const char* level, const std::string& message);

    std::ofstream file_;
};

}  // namespace sis
