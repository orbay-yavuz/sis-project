#pragma once

#include <stdexcept>
#include <string>

#include "sis/student.hpp"

namespace sis {

// Thrown for invalid user input (bad id, empty name, malformed email...).
class ValidationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

int parseId(const std::string& text);
void validateId(int id);
void validateText(const std::string& field, const std::string& value);
void validateEmail(const std::string& email);
void validateStudent(const Student& student);
void validateUpdate(const StudentUpdate& update);

}  // namespace sis
