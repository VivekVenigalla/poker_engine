#include <gtest/gtest.h>
#include "poker_engine/types.hpp"

TEST(CheckValue, SimpleTest) {
    Card check{12};
    EXPECT_EQ(check.getValue(), "K of clubs");
}
