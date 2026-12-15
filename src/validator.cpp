#include "sis/validator.hpp"

#include <cctype>
#include <limits>
#include <regex>

namespace sis {

namespace {
constexpr std::size_t kMaxTextLength = 50;
constexpr std::size_t kMaxEmailLength = 100;
}  // namespace

int parseId(const std::string& text) {
    if (text.empty()) {
        throw ValidationError("id is required");
    }
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw ValidationError("id must be a positive integer, got '" + text + "'");
        }
    }
    long long value = 0;
    try {
        value = std::stoll(text);
    } catch (const std::out_of_range&) {
        throw ValidationError("id is too large");
    }
    if (value > std::numeric_limits<int>::max()) {
        throw ValidationError("id is too large");
    }
    const int id = static_cast<int>(value);
    validateId(id);
    return id;
}

void validateId(int id) {
    if (id <= 0) {
        throw ValidationError("id must be a positive integer");
    }
}

void validateText(const std::string& field, const std::string& value) {
    const auto first = value.find_first_not_of(" \t");
    if (first == std::string::npos) {
        throw ValidationError(field + " must not be empty");
    }
    if (value.size() > kMaxTextLength) {
        throw ValidationError(field + " must be at most " + std::to_string(kMaxTextLength) +
                              " characters");
    }
}

void validateEmail(const std::string& email) {
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}$)");
    if (email.size() > kMaxEmailLength || !std::regex_match(email, pattern)) {
        throw ValidationError("invalid email address '" + email + "'");
    }
}

void validateStudent(const Student& student) {
    validateId(student.id);
    validateText("name", student.name);
    validateText("surname", student.surname);
    validateText("department", student.department);
    validateEmail(student.email);
}

void validateUpdate(const StudentUpdate& update) {
    if (update.empty()) {
        throw ValidationError("nothing to update: give at least one of --name, --surname, --dept, --email");
    }
    if (update.name) validateText("name", *update.name);
    if (update.surname) validateText("surname", *update.surname);
    if (update.department) validateText("department", *update.department);
    if (update.email) validateEmail(*update.email);
}

}  // namespace sis
