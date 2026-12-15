#pragma once

#include <map>
#include <string>
#include <vector>

namespace sis {

// Exit codes returned by the CLI.
enum ExitCode : int {
    kExitOk = 0,
    kExitError = 1,       // database / runtime error, or record not found
    kExitUsage = 2,       // invalid command, option or input value
};

// Parses "--key value" pairs. Throws ValidationError on unknown options,
// missing values or repeated options.
std::map<std::string, std::string> parseOptions(const std::vector<std::string>& args,
                                                const std::vector<std::string>& allowed);

// Runs one CLI command (args excludes the program name) and returns the exit code.
int run(const std::vector<std::string>& args);

}  // namespace sis
