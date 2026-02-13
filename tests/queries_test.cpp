#include <gtest/gtest.h>
#include "queries.hpp"

using namespace geometry;
using namespace geometry::queries;

TEST(DistanceToPointTest, PointToCircle) {
    Circle c{{0, 0}, 5};
    Point2D p{10, 0};

    double dist = DistanceToPoint(c, p);
    EXPECT_NEAR(dist, 5.0, 1e-9);
}

TEST(DistanceToPointTest, PointInsideCircle) {
    Circle c{{0, 0}, 5};
    Point2D p{3, 0};

    double dist = DistanceToPoint(c, p);
    EXPECT_NEAR(dist, 0.0, 1e-9);
}

TEST(DistanceToPointTest, PointToLine) {
    Line l{{0, 0}, {10, 0}};
    Point2D p{5, 5};

    double dist = DistanceToPoint(l, p);
    EXPECT_NEAR(dist, 5.0, 1e-9);
}

TEST(GetBoundBoxTest, Circle) {
    Circle c{{5, 5}, 3};
    auto bb = GetBoundBox(c);

    EXPECT_EQ(bb.min_x, 2.0);
    EXPECT_EQ(bb.min_y, 2.0);
    EXPECT_EQ(bb.max_x, 8.0);
    EXPECT_EQ(bb.max_y, 8.0);
}

TEST(GetHeightTest, Circle) {
    Circle c{{0, 10}, 5};
    EXPECT_EQ(GetHeight(c), 15.0);
}

TEST(BoundingBoxesOverlapTest, Overlapping) {
    Circle c1{{0, 0}, 5};
    Circle c2{{5, 0}, 5};

    EXPECT_TRUE(BoundingBoxesOverlap(c1, c2));
}

TEST(BoundingBoxesOverlapTest, NotOverlapping) {
    Circle c1{{0, 0}, 1};
    Circle c2{{10, 10}, 1};

    EXPECT_FALSE(BoundingBoxesOverlap(c1, c2));
}

TEST(DistanceBetweenShapesTest, CircleCircle) {
    Circle c1{{0, 0}, 5};
    Circle c2{{20, 0}, 5};

    auto dist = DistanceBetweenShapes(c1, c2);
    ASSERT_TRUE(dist.has_value());
    EXPECT_NEAR(*dist, 10.0, 1e-9);
}

TEST(DistanceBetweenShapesTest, LineLine) {
    Line l1{{0, 0}, {1, 0}};
    Line l2{{0, 5}, {1, 5}};

    auto dist = DistanceBetweenShapes(l1, l2);
    ASSERT_TRUE(dist.has_value());
    EXPECT_NEAR(*dist, 5.0, 1e-9);
}

TEST(DistanceBetweenShapesTest, UnsupportedShapes) {
    Triangle t{{0, 0}, {1, 0}, {0.5, 1}};
    Rectangle r{{0, 0}, 1, 1};

    auto dist = DistanceBetweenShapes(t, r);
    EXPECT_FALSE(dist.has_value());
}
