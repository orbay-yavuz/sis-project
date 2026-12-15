#include "sis/database.hpp"

#include <cstdlib>

namespace sis {

namespace {

// libpq error messages end with a newline; strip it for clean output.
std::string trimmed(std::string text) {
    while (!text.empty() && (text.back() == '\n' || text.back() == ' ')) text.pop_back();
    return text;
}

std::string envOr(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return (value != nullptr && *value != '\0') ? value : fallback;
}

// Turns PostgreSQL constraint violations into readable messages.
[[noreturn]] void rethrowConstraint(const pqxx::unique_violation& e) {
    const std::string what = e.what();
    if (what.find("students_email_key") != std::string::npos) {
        throw DatabaseError("a student with this email already exists");
    }
    if (what.find("students_pkey") != std::string::npos) {
        throw DatabaseError("a student with this id already exists");
    }
    throw DatabaseError("unique constraint violated: " + trimmed(what));
}

Student rowToStudent(const pqxx::row& row) {
    Student s;
    s.id = row["id"].as<int>();
    s.name = row["name"].as<std::string>();
    s.surname = row["surname"].as<std::string>();
    s.department = row["department"].as<std::string>();
    s.email = row["email"].as<std::string>();
    return s;
}

}  // namespace

std::string connectionStringFromEnv() {
    return "host=" + envOr("DB_HOST", "localhost") + " port=" + envOr("DB_PORT", "5432") +
           " dbname=" + envOr("POSTGRES_DB", "sis") + " user=" + envOr("POSTGRES_USER", "sis_user") +
           " password=" + envOr("POSTGRES_PASSWORD", "") + " connect_timeout=5";
}

std::unique_ptr<pqxx::connection> connect(const std::string& connectionString) {
    try {
        return std::make_unique<pqxx::connection>(connectionString);
    } catch (const pqxx::broken_connection& e) {
        throw DatabaseError("cannot connect to the database: " + trimmed(e.what()));
    }
}

StudentRepository::StudentRepository(pqxx::connection& connection) : connection_(connection) {}

void StudentRepository::add(const Student& student) {
    try {
        pqxx::work tx(connection_);
        tx.exec_params(
            "INSERT INTO students (id, name, surname, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            student.id, student.name, student.surname, student.department, student.email);
        tx.commit();
    } catch (const pqxx::unique_violation& e) {
        rethrowConstraint(e);
    }
}

std::vector<Student> StudentRepository::list() {
    pqxx::read_transaction tx(connection_);
    const pqxx::result rows =
        tx.exec("SELECT id, name, surname, department, email FROM students ORDER BY id");
    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        students.push_back(rowToStudent(row));
    }
    return students;
}

std::optional<Student> StudentRepository::find(int id) {
    pqxx::read_transaction tx(connection_);
    const pqxx::result rows = tx.exec_params(
        "SELECT id, name, surname, department, email FROM students WHERE id = $1", id);
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToStudent(rows[0]);
}

bool StudentRepository::update(int id, const StudentUpdate& update) {
    try {
        pqxx::work tx(connection_);
        // COALESCE keeps the old value when a field is not given (NULL parameter).
        const pqxx::result result = tx.exec_params(
            "UPDATE students SET "
            "  name = COALESCE($2, name), "
            "  surname = COALESCE($3, surname), "
            "  department = COALESCE($4, department), "
            "  email = COALESCE($5, email), "
            "  updated_at = now() "
            "WHERE id = $1",
            id, update.name, update.surname, update.department, update.email);
        tx.commit();
        return result.affected_rows() == 1;
    } catch (const pqxx::unique_violation& e) {
        rethrowConstraint(e);
    }
}

bool StudentRepository::remove(int id) {
    pqxx::work tx(connection_);
    const pqxx::result result = tx.exec_params("DELETE FROM students WHERE id = $1", id);
    tx.commit();
    return result.affected_rows() == 1;
}

}  // namespace sis
