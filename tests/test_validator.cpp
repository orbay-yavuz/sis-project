// Unit tests: input validation (no database needed)
#include <gtest/gtest.h>

#include "sis/validator.hpp"

using sis::ValidationError;

TEST(ParseId, AcceptsPositiveInteger) {
    EXPECT_EQ(sis::parseId("1001"), 1001);
}

TEST(ParseId, RejectsZeroNegativeAndText) {
    EXPECT_THROW(sis::parseId("0"), ValidationError);
    EXPECT_THROW(sis::parseId("-5"), ValidationError);
    EXPECT_THROW(sis::parseId("12a"), ValidationError);
    EXPECT_THROW(sis::parseId(""), ValidationError);
}

TEST(ParseId, RejectsOverflow) {
    EXPECT_THROW(sis::parseId("99999999999"), ValidationError);
}

TEST(ValidateEmail, AcceptsValidAddresses) {
    EXPECT_NO_THROW(sis::validateEmail("ali@school.edu"));
    EXPECT_NO_THROW(sis::validateEmail("ali.yilmaz+cse@stu.fbu.edu.tr"));
}

TEST(ValidateEmail, RejectsMalformedAddresses) {
    EXPECT_THROW(sis::validateEmail("ali"), ValidationError);
    EXPECT_THROW(sis::validateEmail("ali@"), ValidationError);
    EXPECT_THROW(sis::validateEmail("ali@school"), ValidationError);
    EXPECT_THROW(sis::validateEmail("a li@school.edu"), ValidationError);
}

TEST(ValidateText, RejectsEmptyAndTooLong) {
    EXPECT_THROW(sis::validateText("name", ""), ValidationError);
    EXPECT_THROW(sis::validateText("name", "   "), ValidationError);
    EXPECT_THROW(sis::validateText("name", std::string(51, 'a')), ValidationError);
    EXPECT_NO_THROW(sis::validateText("name", "Ali"));
}

TEST(ValidateUpdate, RequiresAtLeastOneField) {
    sis::StudentUpdate update;
    EXPECT_THROW(sis::validateUpdate(update), ValidationError);
    update.email = "new@school.edu";
    EXPECT_NO_THROW(sis::validateUpdate(update));
}
