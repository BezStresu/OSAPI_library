// Include google test
#include <gtest/gtest.h>

// Include our application files
#include "todo.hpp"


TEST(osfes, 00_warmup) {
    EXPECT_EQ(123, todo()) << "The todo() function should return int value of 123";
}