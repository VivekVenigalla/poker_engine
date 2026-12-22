#include <gtest/gtest.h>
#include "poker_engine/types.hpp"
#include <stdexcept>

TEST(CardTest, CardToStringSimpleTest) {
    poker::FrenchSuitedCard check(12);
    EXPECT_EQ(check.toString(), "K of clubs");
}

// Test if invalid indices give a out of bounds exception
TEST(CardTest, CardCostructorExceptionHandling) {
    EXPECT_THROW(poker::FrenchSuitedCard(65), std::out_of_range);
}
