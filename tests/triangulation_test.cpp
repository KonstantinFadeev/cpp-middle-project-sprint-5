#include <gtest/gtest.h>
#include "triangulation.hpp"

using namespace geometry;
using namespace geometry::triangulation;

TEST(DelaunayTriangulationTest, TooFewPoints) {
    std::vector<Point2D> points = {{0, 0}, {1, 1}};

    auto result = DelaunayTriangulation(points);
    EXPECT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), "At least three points are required for triangulation.");
}

TEST(DelaunayTriangulationTest, SimpleTriangle) {
    std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}};

    auto result = DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_GE(result->size(), 1);
}

TEST(DelaunayTriangulationTest, FivePoints) {
    std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

    auto result = DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());
    EXPECT_GE(result->size(), 1);
}

TEST(DelaunayTriangleTest, ContainsPoint) {
    DelaunayTriangle dt{{0, 0}, {10, 0}, {5, 8}};

    Point2D inside{5, 4};
    EXPECT_TRUE(dt.ContainsPoint(inside));
}

TEST(DelaunayTriangleTest, SharesEdge) {
    DelaunayTriangle dt1{{0, 0}, {10, 0}, {5, 8}};
    DelaunayTriangle dt2{{10, 0}, {15, 0}, {5, 8}};

    EXPECT_TRUE(dt1.SharesEdge(dt2));
}
