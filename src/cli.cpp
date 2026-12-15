#include "sis/cli.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>

#include "sis/database.hpp"
#include "sis/logger.hpp"
#include "sis/validator.hpp"
#include "sis/version.hpp"

namespace sis {

namespace {

void printUsage(std::ostream& out) {
    out << "Student Information System v" << kVersion << "\n\n"
        << "Usage:\n"
        << "  sis add    --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
        << "  sis list\n"
        << "  sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
        << "  sis delete --id <id>\n"
        << "  sis help | --version\n";
}

std::optional<std::string> optionalValue(const std::map<std::string, std::string>& opts,
                                         const std::string& key) {
    const auto it = opts.find(key);
    if (it == opts.end()) return std::nullopt;
    return it->second;
}

std::string required(const std::map<std::string, std::string>& opts, const std::string& key) {
    const auto value = optionalValue(opts, key);
    if (!value) throw ValidationError("missing required option --" + key);
    return *value;
}

void printTable(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(16) << "NAME" << std::setw(16)
              << "SURNAME" << std::setw(12) << "DEPT" << "EMAIL\n";
    for (const auto& s : students) {
        std::cout << std::left << std::setw(8) << s.id << std::setw(16) << s.name << std::setw(16)
                  << s.surname << std::setw(12) << s.department << s.email << "\n";
    }
    std::cout << students.size() << " student(s)\n";
}

int cmdAdd(StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = parseOptions(args, {"id", "name", "surname", "dept", "email"});
    Student s;
    s.id = parseId(required(opts, "id"));
    s.name = required(opts, "name");
    s.surname = required(opts, "surname");
    s.department = required(opts, "dept");
    s.email = required(opts, "email");
    validateStudent(s);

    repo.add(s);
    Logger::instance().info("add id=" + std::to_string(s.id));
    std::cout << "Student " << s.id << " added.\n";
    return kExitOk;
}

int cmdList(StudentRepository& repo, const std::vector<std::string>& args) {
    parseOptions(args, {});
    const auto students = repo.list();
    Logger::instance().info("list count=" + std::to_string(students.size()));
    printTable(students);
    return kExitOk;
}

int cmdUpdate(StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = parseOptions(args, {"id", "name", "surname", "dept", "email"});
    const int id = parseId(required(opts, "id"));
    StudentUpdate update;
    update.name = optionalValue(opts, "name");
    update.surname = optionalValue(opts, "surname");
    update.department = optionalValue(opts, "dept");
    update.email = optionalValue(opts, "email");
    validateUpdate(update);

    if (!repo.update(id, update)) {
        Logger::instance().error("student " + std::to_string(id) + " not found");
        return kExitError;
    }
    Logger::instance().info("update id=" + std::to_string(id));
    std::cout << "Student " << id << " updated.\n";
    return kExitOk;
}

int cmdDelete(StudentRepository& repo, const std::vector<std::string>& args) {
    const auto opts = parseOptions(args, {"id"});
    const int id = parseId(required(opts, "id"));

    if (!repo.remove(id)) {
        Logger::instance().error("student " + std::to_string(id) + " not found");
        return kExitError;
    }
    Logger::instance().info("delete id=" + std::to_string(id));
    std::cout << "Student " << id << " deleted.\n";
    return kExitOk;
}

}  // namespace

std::map<std::string, std::string> parseOptions(const std::vector<std::string>& args,
                                                const std::vector<std::string>& allowed) {
    std::map<std::string, std::string> opts;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& arg = args[i];
        if (arg.rfind("--", 0) != 0 || arg.size() == 2) {
            throw ValidationError("unexpected argument '" + arg + "'");
        }
        const std::string key = arg.substr(2);
        if (std::find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            throw ValidationError("unknown option '" + arg + "'");
        }
        if (i + 1 >= args.size()) {
            throw ValidationError("option '" + arg + "' needs a value");
        }
        if (!opts.emplace(key, args[++i]).second) {
            throw ValidationError("option '" + arg + "' given more than once");
        }
    }
    return opts;
}

int run(const std::vector<std::string>& args) {
    if (args.empty()) {
        printUsage(std::cerr);
        return kExitUsage;
    }
    const std::string& command = args[0];
    const std::vector<std::string> rest(args.begin() + 1, args.end());

    if (command == "help" || command == "--help" || command == "-h") {
        printUsage(std::cout);
        return kExitOk;
    }
    if (command == "--version" || command == "version") {
        std::cout << "sis " << kVersion << "\n";
        return kExitOk;
    }

    auto& log = Logger::instance();
    try {
        int (*handler)(StudentRepository&, const std::vector<std::string>&) = nullptr;
        if (command == "add") handler = cmdAdd;
        else if (command == "list") handler = cmdList;
        else if (command == "update") handler = cmdUpdate;
        else if (command == "delete") handler = cmdDelete;
        else {
            log.error("unknown command '" + command + "' (see: sis help)");
            return kExitUsage;
        }

        auto connection = connect(connectionStringFromEnv());
        StudentRepository repo(*connection);
        return handler(repo, rest);
    } catch (const ValidationError& e) {
        log.error(e.what());
        return kExitUsage;
    } catch (const DatabaseError& e) {
        log.error(e.what());
        return kExitError;
    } catch (const std::exception& e) {
        log.error(std::string("unexpected error: ") + e.what());
        return kExitError;
    }
}

}  // namespace sis
