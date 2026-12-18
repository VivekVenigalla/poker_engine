#include <gtest/gtest.h>
#include "poker_engine/core.hpp"

TEST(AddTwoNumbers, IdentityRule) {
    EXPECT_EQ(addTwoNumbers(1,0), 1);
}
