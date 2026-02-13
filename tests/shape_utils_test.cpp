#include <gtest/gtest.h>
#include "shape_utils.hpp"
#include "queries.hpp"

using namespace geometry;
using namespace geometry::utils;

TEST(ParseShapesTest, ParseCircle) {
    auto shapes = ParseShapes("circle 0 0 5");
    ASSERT_EQ(shapes.size(), 1);
    EXPECT_TRUE(std::holds_alternative<Circle>(shapes[0]));
}

TEST(ParseShapesTest, ParseLine) {
    auto shapes = ParseShapes("line 0 0 10 10");
    ASSERT_EQ(shapes.size(), 1);
    EXPECT_TRUE(std::holds_alternative<Line>(shapes[0]));
}

TEST(ParseShapesTest, ParseMultiple) {
    auto shapes = ParseShapes("circle 0 0 5; line 1 2 3 4; triangle 0 0 1 0 0.5 1");
    EXPECT_EQ(shapes.size(), 3);
}

TEST(ParseShapesTest, InvalidShapes) {
    auto shapes = ParseShapes("circle 0 0 -1; badshape; line 1 2");
    EXPECT_EQ(shapes.size(), 0);
}

TEST(FindAllCollisionsTest, NoCollisions) {
    std::vector<Shape> shapes = {
        Circle{{0, 0}, 1},
        Circle{{10, 10}, 1}
    };

    auto collisions = FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 0);
}

TEST(FindAllCollisionsTest, WithCollisions) {
    std::vector<Shape> shapes = {
        Circle{{0, 0}, 5},
        Circle{{5, 0}, 5}
    };

    auto collisions = FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 1);
}

TEST(FindHighestShapeTest, EmptyVector) {
    std::vector<Shape> shapes;
    auto result = FindHighestShape(shapes);
    EXPECT_FALSE(result.has_value());
}

TEST(FindHighestShapeTest, FindHighest) {
    std::vector<Shape> shapes = {
        Circle{{0, 0}, 5},
        Circle{{0, 10}, 3},
        Circle{{0, 5}, 2}
    };

    auto result = FindHighestShape(shapes);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, 1);
}
