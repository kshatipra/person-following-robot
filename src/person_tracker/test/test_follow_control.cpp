#include <gtest/gtest.h>

#include "person_tracker/follow_control.hpp"

TEST(Follow, DrivesToAPersonFarAhead)
{
    const Speed speed = follow({3.0, 0.0});
    EXPECT_GT(speed.forward, 0.0);
    EXPECT_DOUBLE_EQ(speed.turn, 0.0);
}

TEST(Follow, StopsOneMetreAway)
{
    EXPECT_DOUBLE_EQ(follow({1.0, 0.0}).forward, 0.0);
    EXPECT_DOUBLE_EQ(follow({0.5, 0.0}).forward, 0.0);  // too close, but never backwards
}

TEST(Follow, TurnsTowardsThePerson)
{
    EXPECT_GT(follow({2.0, 1.0}).turn, 0.0);   // left
    EXPECT_LT(follow({2.0, -1.0}).turn, 0.0);  // right
}

TEST(Follow, OnlyTurnsWhenThePersonIsBehind)
{
    EXPECT_DOUBLE_EQ(follow({-2.0, 0.5}).forward, 0.0);
}

TEST(Follow, NeverGoesFasterThanAllowed)
{
    EXPECT_DOUBLE_EQ(follow({100.0, 0.0}).forward, 0.8);
}

TEST(Search, TurnsToTheSideWhereThePersonWasLastSeen)
{
    EXPECT_GT(search({1.0, 0.5}).turn, 0.0);
    EXPECT_LT(search({1.0, -0.5}).turn, 0.0);
    EXPECT_DOUBLE_EQ(search({1.0, 0.5}).forward, 0.0);
}
