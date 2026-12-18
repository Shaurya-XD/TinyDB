#include <array>
#include <span>

#include <gtest/gtest.h>

TEST(Toolchain, EmptySpanIsValid)
{
    const std::array<int, 1> values{42};
    const std::span<const int> view{values};

    EXPECT_TRUE(view.first(0).empty());
}