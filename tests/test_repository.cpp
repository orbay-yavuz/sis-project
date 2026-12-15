// Integration tests: StudentRepository against a real PostgreSQL.
// They run in a separate schema (sis_test) so real data is never touched,
// and are skipped when no database is reachable.
#include <gtest/gtest.h>

#include <cstdlib>
#include <fstream>
#include <memory>
#include <sstream>

#include "sis/database.hpp"

namespace {

std::string readFile(const std::string& path) {
    std::ifstream in(path);
    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

sis::Student makeStudent(int id, const std::string& email) {
    return sis::Student{id, "Ali", "Yilmaz", "CSE", email};
}

class RepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        try {
            connection_ = sis::connect(sis::connectionStringFromEnv());
        } catch (const sis::DatabaseError& e) {
            // In CI (SIS_REQUIRE_DB=1) a missing database is a failure, not a skip.
            if (std::getenv("SIS_REQUIRE_DB") != nullptr) {
                FAIL() << "database required but not available: " << e.what();
            }
            GTEST_SKIP() << "database not available: " << e.what();
        }
        pqxx::work tx(*connection_);
        tx.exec("DROP SCHEMA IF EXISTS sis_test CASCADE");
        tx.exec("CREATE SCHEMA sis_test");
        tx.exec("SET search_path TO sis_test");
        tx.exec(readFile(std::string(SIS_SQL_DIR) + "/init.sql"));
        tx.commit();
        // Session-level search_path: the repository's queries use sis_test.students
        connection_->set_session_var("search_path", "sis_test");
        repo_ = std::make_unique<sis::StudentRepository>(*connection_);
    }

    void TearDown() override {
        if (connection_) {
            pqxx::work tx(*connection_);
            tx.exec("DROP SCHEMA IF EXISTS sis_test CASCADE");
            tx.commit();
        }
    }

    std::unique_ptr<pqxx::connection> connection_;
    std::unique_ptr<sis::StudentRepository> repo_;
};

TEST_F(RepositoryTest, AddThenFindAndList) {
    repo_->add(makeStudent(1001, "ali@school.edu"));
    const auto found = repo_->find(1001);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->email, "ali@school.edu");
    EXPECT_EQ(repo_->list().size(), 1u);
}

TEST_F(RepositoryTest, DuplicateIdAndEmailAreRejected) {
    repo_->add(makeStudent(1001, "ali@school.edu"));
    EXPECT_THROW(repo_->add(makeStudent(1001, "other@school.edu")), sis::DatabaseError);
    EXPECT_THROW(repo_->add(makeStudent(1002, "ali@school.edu")), sis::DatabaseError);
    EXPECT_EQ(repo_->list().size(), 1u);
}

TEST_F(RepositoryTest, UpdateChangesOnlyGivenFields) {
    repo_->add(makeStudent(1001, "ali@school.edu"));
    sis::StudentUpdate update;
    update.email = "ali.yilmaz@school.edu";
    EXPECT_TRUE(repo_->update(1001, update));
    const auto s = repo_->find(1001);
    ASSERT_TRUE(s.has_value());
    EXPECT_EQ(s->email, "ali.yilmaz@school.edu");
    EXPECT_EQ(s->name, "Ali");  // untouched
    EXPECT_FALSE(repo_->update(9999, update));
}

TEST_F(RepositoryTest, FailedUpdateIsRolledBack) {
    repo_->add(makeStudent(1001, "ali@school.edu"));
    repo_->add(makeStudent(1002, "ayse@school.edu"));
    sis::StudentUpdate update;
    update.name = "Changed";
    update.email = "ali@school.edu";  // violates UNIQUE -> whole transaction rolls back
    EXPECT_THROW(repo_->update(1002, update), sis::DatabaseError);
    const auto s = repo_->find(1002);
    ASSERT_TRUE(s.has_value());
    EXPECT_EQ(s->name, "Ali");  // name change was not committed either
    EXPECT_EQ(s->email, "ayse@school.edu");
}

TEST_F(RepositoryTest, DeleteRemovesRecord) {
    repo_->add(makeStudent(1001, "ali@school.edu"));
    EXPECT_TRUE(repo_->remove(1001));
    EXPECT_FALSE(repo_->find(1001).has_value());
    EXPECT_FALSE(repo_->remove(1001));
}

TEST_F(RepositoryTest, ListIsOrderedById) {
    repo_->add(makeStudent(30, "c@school.edu"));
    repo_->add(makeStudent(10, "a@school.edu"));
    repo_->add(makeStudent(20, "b@school.edu"));
    const auto all = repo_->list();
    ASSERT_EQ(all.size(), 3u);
    EXPECT_EQ(all[0].id, 10);
    EXPECT_EQ(all[2].id, 30);
}

}  // namespace
