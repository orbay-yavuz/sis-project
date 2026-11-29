#include <iostream>
#include <string>

#include "sis/version.hpp"

namespace {
void printUsage() {
    std::cout << "Student Information System v" << sis::kVersion << "\n\n"
              << "Usage:\n"
              << "  sis add    --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
              << "  sis delete --id <id>\n";
}
}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    const std::string command = argv[1];
    std::cerr << "Command '" << command << "' is not implemented yet.\n";
    return 1;
}
