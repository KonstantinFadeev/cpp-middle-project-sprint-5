#include <gtest/gtest.h>
#include "intersections.hpp"

using namespace geometry;
using namespace geometry::intersections;

TEST(IntersectionVisitorTest, LineLineIntersection) {
    Shape s1 = Line{{0, 0}, {10, 10}};
    Shape s2 = Line{{0, 10}, {10, 0}};

    IntersectionVisitor visitor;
    auto result = std::visit(visitor, s1, s2);

    ASSERT_TRUE(result.has_value());
    EXPECT_NEAR(result->x, 5.0, 1e-9);
    EXPECT_NEAR(result->y, 5.0, 1e-9);
}

TEST(IntersectionVisitorTest, LineLineNoIntersection) {
    Shape s1 = Line{{0, 0}, {1, 0}};
    Shape s2 = Line{{0, 1}, {1, 1}};

    IntersectionVisitor visitor;
    auto result = std::visit(visitor, s1, s2);

    EXPECT_FALSE(result.has_value());
}

TEST(IntersectionVisitorTest, LineCircleIntersection) {
    Shape s1 = Line{{-5, 0}, {5, 0}};
    Shape s2 = Circle{{0, 0}, 3.0};

    IntersectionVisitor visitor;
    auto result = std::visit(visitor, s1, s2);

    ASSERT_TRUE(result.has_value());
    EXPECT_NEAR(std::abs(result->x), 3.0, 1e-9);
    EXPECT_NEAR(result->y, 0.0, 1e-9);
}

TEST(IntersectionVisitorTest, CircleCircleIntersection) {
    Shape s1 = Circle{{0, 0}, 5.0};
    Shape s2 = Circle{{8, 0}, 5.0};

    IntersectionVisitor visitor;
    auto result = std::visit(visitor, s1, s2);

    ASSERT_TRUE(result.has_value());
    EXPECT_NEAR(result->x, 4.0, 1e-9);
}

TEST(IntersectionVisitorTest, UnsupportedShapes) {
    Shape s1 = Triangle{{0, 0}, {1, 0}, {0.5, 1}};
    Shape s2 = Rectangle{{0, 0}, 1, 1};

    IntersectionVisitor visitor;
    EXPECT_THROW(std::visit(visitor, s1, s2), std::logic_error);
}
