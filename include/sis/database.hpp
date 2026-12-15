#pragma once

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "sis/student.hpp"

namespace sis {

// Thrown for database problems with a user-friendly message
// (connection failure, duplicate id/email, ...).
class DatabaseError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Builds a libpq connection string from DB_HOST, DB_PORT, POSTGRES_DB,
// POSTGRES_USER and POSTGRES_PASSWORD.
std::string connectionStringFromEnv();

std::unique_ptr<pqxx::connection> connect(const std::string& connectionString);

// All SQL lives here. Every public method runs in its own transaction:
// it is committed at the end, or rolled back automatically if anything throws.
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& connection);

    void add(const Student& student);
    std::vector<Student> list();
    std::optional<Student> find(int id);
    bool update(int id, const StudentUpdate& update);  // false if id does not exist
    bool remove(int id);                               // false if id does not exist

private:
    pqxx::connection& connection_;
};

}  // namespace sis
