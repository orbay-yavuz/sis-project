#include <string>
#include <vector>

#include "sis/cli.hpp"
#include "sis/logger.hpp"

int main(int argc, char* argv[]) {
    sis::Logger::instance().initFromEnv();
    const std::vector<std::string> args(argv + 1, argv + argc);
    return sis::run(args);
}
