#include <gtest/gtest.h>
#include "poker_engine/types.hpp"

TEST(ToStirng, SimpleTest) {
    Card check(12);
    EXPECT_EQ(check.toString(), "K of clubs");
}


TEST(CardConstructor)