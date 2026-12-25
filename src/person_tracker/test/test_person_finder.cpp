#include <gtest/gtest.h>

#include <limits>
#include <vector>

#include "person_tracker/person_finder.hpp"

TEST(ScanToPoints, SkipsBeamsThatHitNothing)
{
    const float nothing = std::numeric_limits<float>::infinity();
    const auto points = scan_to_points({2.0F, nothing, 12.0F}, 0.0, 0.1, 12.0);
    ASSERT_EQ(points.size(), 1u);
    EXPECT_NEAR(points[0].x, 2.0, 1e-6);
}

TEST(FindPersonSizedThings, FindsThePersonButNotTheWall)
{
    std::vector<Point> points = {{2.0, -0.2}, {1.9, 0.0}, {2.0, 0.2}};  // 0.4 m wide
    for (int i = 0; i < 20; ++i) {
        points.push_back({4.0, 1.0 + 0.1 * i});  // 1.9 m wide
    }
    const auto found = find_person_sized_things(points);
    ASSERT_EQ(found.size(), 1u);
    EXPECT_NEAR(found[0].y, 0.0, 1e-9);
}

TEST(FindPersonSizedThings, HandlesAnEmptyScan)
{
    EXPECT_TRUE(find_person_sized_things({}).empty());
}

TEST(PersonFinder, StartsWithTheClosestPerson)
{
    PersonFinder finder;
    const auto person = finder.update({{2.5, 0.0}, {1.5, 0.0}});
    ASSERT_TRUE(person);
    EXPECT_DOUBLE_EQ(person->x, 1.5);
}

TEST(PersonFinder, StaysWithTheSamePersonWhenAnotherOneComesCloser)
{
    PersonFinder finder;
    finder.update({{2.0, 0.0}});
    const auto person = finder.update({{0.5, 0.5}, {2.1, 0.0}});
    ASSERT_TRUE(person);
    EXPECT_DOUBLE_EQ(person->x, 2.1);
}

TEST(PersonFinder, LooksForSomeoneNewAfterOneSecond)
{
    PersonFinder finder;
    finder.update({{2.0, 0.0}});
    EXPECT_FALSE(finder.update({{1.0, 1.5}}));  // too far away to be the same person
    for (int i = 0; i < 9; ++i) {
        finder.update({});
    }
    EXPECT_TRUE(finder.update({{1.0, 1.5}}));
}
