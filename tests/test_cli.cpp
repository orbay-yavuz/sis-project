// Unit tests: command-line option parsing (no database needed)
#include <gtest/gtest.h>

#include "sis/cli.hpp"
#include "sis/validator.hpp"

using sis::ValidationError;

TEST(ParseOptions, ParsesKeyValuePairs) {
    const auto opts = sis::parseOptions({"--id", "1001", "--name", "Ali"}, {"id", "name"});
    EXPECT_EQ(opts.at("id"), "1001");
    EXPECT_EQ(opts.at("name"), "Ali");
}

TEST(ParseOptions, RejectsUnknownMissingAndDuplicateOptions) {
    EXPECT_THROW(sis::parseOptions({"--age", "20"}, {"id"}), ValidationError);
    EXPECT_THROW(sis::parseOptions({"--id"}, {"id"}), ValidationError);
    EXPECT_THROW(sis::parseOptions({"--id", "1", "--id", "2"}, {"id"}), ValidationError);
    EXPECT_THROW(sis::parseOptions({"1001"}, {"id"}), ValidationError);
}

TEST(Run, HelpAndVersionSucceedWithoutDatabase) {
    EXPECT_EQ(sis::run({"help"}), sis::kExitOk);
    EXPECT_EQ(sis::run({"--version"}), sis::kExitOk);
}

TEST(Run, InvalidInputReturnsUsageError) {
    EXPECT_EQ(sis::run({}), sis::kExitUsage);
    EXPECT_EQ(sis::run({"frobnicate"}), sis::kExitUsage);
}
