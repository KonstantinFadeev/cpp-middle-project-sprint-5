#include <gtest/gtest.h>
#include "geometry.hpp"

using namespace geometry;

TEST(Point2DTest, Construction) {
    Point2D p1;
    EXPECT_EQ(p1.x, 0.0);
    EXPECT_EQ(p1.y, 0.0);

    Point2D p2{3.0, 4.0};
    EXPECT_EQ(p2.x, 3.0);
    EXPECT_EQ(p2.y, 4.0);
}

TEST(Point2DTest, Operators) {
    Point2D p1{1.0, 2.0};
    Point2D p2{3.0, 4.0};

    auto sum = p1 + p2;
    EXPECT_EQ(sum.x, 4.0);
    EXPECT_EQ(sum.y, 6.0);

    auto diff = p2 - p1;
    EXPECT_EQ(diff.x, 2.0);
    EXPECT_EQ(diff.y, 2.0);

    auto scaled = p1 * 2.0;
    EXPECT_EQ(scaled.x, 2.0);
    EXPECT_EQ(scaled.y, 4.0);
}

TEST(Point2DTest, GeometricOperations) {
    Point2D p1{3.0, 4.0};
    EXPECT_NEAR(p1.Length(), 5.0, 1e-9);

    Point2D p2{1.0, 0.0};
    Point2D p3{0.0, 1.0};
    EXPECT_NEAR(p2.Cross(p3), 1.0, 1e-9);
    EXPECT_NEAR(p2.Dot(p3), 0.0, 1e-9);
}

TEST(Point2DTest, Distance) {
    Point2D p1{0.0, 0.0};
    Point2D p2{3.0, 4.0};
    EXPECT_NEAR(p1.DistanceTo(p2), 5.0, 1e-9);
}

TEST(CircleTest, BoundingBox) {
    Circle c{{5.0, 5.0}, 3.0};
    auto bb = c.BoundBox();

    EXPECT_EQ(bb.min_x, 2.0);
    EXPECT_EQ(bb.min_y, 2.0);
    EXPECT_EQ(bb.max_x, 8.0);
    EXPECT_EQ(bb.max_y, 8.0);
}

TEST(TriangleTest, Area) {
    Triangle t{{0, 0}, {4, 0}, {0, 3}};
    EXPECT_NEAR(t.Area(), 6.0, 1e-9);
}

TEST(RectangleTest, Vertices) {
    Rectangle r{{0, 0}, 2, 3};
    auto vertices = r.Vertices();

    EXPECT_EQ(vertices.size(), 4);
    EXPECT_EQ(vertices[0].x, 0.0);
    EXPECT_EQ(vertices[0].y, 0.0);
    EXPECT_EQ(vertices[2].x, 2.0);
    EXPECT_EQ(vertices[2].y, 3.0);
}
