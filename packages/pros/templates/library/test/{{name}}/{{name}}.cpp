#include "{{name}}/{{name}}.hpp"

#include <gtest/gtest.h>

TEST({{identifier}}, wraps_at_one_minute) {
    EXPECT_DOUBLE_EQ({{identifier}}::seconds_in_minute(60000), 0.0);
    EXPECT_DOUBLE_EQ({{identifier}}::seconds_in_minute(61250), 1.25);
}
