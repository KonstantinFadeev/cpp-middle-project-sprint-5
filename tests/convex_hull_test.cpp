#include <gtest/gtest.h>
#include "convex_hull.hpp"

using namespace geometry;
using namespace geometry::convex_hull;

TEST(GrahamScanTest, TooFewPoints) {
    std::vector<Point2D> points = {{0, 0}, {1, 1}};

    auto result = GrahamScan(points);
    EXPECT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), "At least three points are required for convex hull.");
}

TEST(GrahamScanTest, SimpleTriangle) {
    std::vector<Point2D> points = {{0, 0}, {1, 0}, {0.5, 1}};

    auto result = GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 3);
}

TEST(GrahamScanTest, SquarePoints) {
    std::vector<Point2D> points = {
        {0, 0}, {1, 0}, {1, 1}, {0, 1}, {0.5, 0.5}
    };

    auto result = GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->size(), 4);
}

TEST(GrahamScanTest, CollinearPoints) {
    std::vector<Point2D> points = {
        {0, 0}, {1, 1}, {2, 2}, {3, 3}
    };

    auto result = GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_GE(result->size(), 2);
}
