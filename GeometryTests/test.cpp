#include "pch.h"
#include "../Geometry/Geometry.cpp"


TEST(VectorTest, DefaultConstructor) {
    Vector v;
    EXPECT_NEAR(v.dx, 0.0, 1e-9);
    EXPECT_NEAR(v.dy, 0.0, 1e-9);
}

TEST(VectorTest, Length) {
    Vector v(3.0, 4.0);
    EXPECT_NEAR(v.length(), 5.0, 1e-9);
}

TEST(VectorTest, Addition) {
    Vector v1(1.0, 2.0);
    Vector v2(3.0, -1.0);
    Vector v3 = v1 + v2;
    EXPECT_NEAR(v3.dx, 4.0, 1e-9);
    EXPECT_NEAR(v3.dy, 1.0, 1e-9);
}

TEST(VectorTest, Subtraction) {
    Vector v1(5.0, 3.0);
    Vector v2(2.0, 1.0);
    Vector v3 = v1 - v2;
    EXPECT_NEAR(v3.dx, 3.0, 1e-9);
    EXPECT_NEAR(v3.dy, 2.0, 1e-9);
}

TEST(VectorTest, MultiplicationByScalar) {
    Vector v(2.0, -3.0);
    Vector v2 = v * 2.5;
    EXPECT_NEAR(v2.dx, 5.0, 1e-9);
    EXPECT_NEAR(v2.dy, -7.5, 1e-9);
}

TEST(VectorTest, DivisionByScalar) {
    Vector v(6.0, -9.0);
    Vector v2 = v / 3.0;
    EXPECT_NEAR(v2.dx, 2.0, 1e-9);
    EXPECT_NEAR(v2.dy, -3.0, 1e-9);
}

TEST(VectorTest, DotProduct) {
    Vector v1(1.0, 2.0);
    Vector v2(3.0, 4.0);
    EXPECT_NEAR(v1.dotProduct(v2), 11.0, 1e-9);
}

TEST(VectorTest, CrossProduct) {
    Vector v1(1.0, 0.0);
    Vector v2(0.0, 1.0);
    EXPECT_NEAR(v1.crossProduct(v2), 1.0, 1e-9);
}


TEST(PointTest, DistanceTo) {
    Point p1(0.0, 0.0);
    Point p2(3.0, 4.0);
    EXPECT_NEAR(p1.distanceTo(p2), 5.0, 1e-9);
}

TEST(PointTest, Rotate) {
    Point p(1.0, 0.0);
    Point center(0.0, 0.0);
    Point rotated = p.rotate(center, M_PI / 2.0);
    EXPECT_NEAR(rotated.x, 0.0, 1e-9);
    EXPECT_NEAR(rotated.y, 1.0, 1e-9);
}


TEST(CircleTest, Perimeter) {
    Circle c(Point(0, 0), 3.0);
    EXPECT_NEAR(c.perimeter(), 2.0 * M_PI * 3.0, 1e-9);
}

TEST(CircleTest, Area) {
    Circle c(Point(0, 0), 2.0);
    EXPECT_NEAR(c.area(), M_PI * 4.0, 1e-9);
}

TEST(CircleTest, ContainsPoint) {
    Circle c(Point(0, 0), 5.0);
    EXPECT_TRUE(c.containsPoint(Point(3.0, 4.0)));
    EXPECT_TRUE(c.containsPoint(Point(0.0, 0.0)));
    EXPECT_FALSE(c.containsPoint(Point(10.0, 10.0)));
}


TEST(RectangleTest, Perimeter) {
    Rectangle r(Point(0, 0), 4.0, 3.0);
    EXPECT_NEAR(r.perimeter(), 14.0, 1e-9);
}

TEST(RectangleTest, Area) {
    Rectangle r(Point(1, 1), 2.0, 3.0);
    EXPECT_NEAR(r.area(), 6.0, 1e-9);
}

TEST(RectangleTest, ContainsPoint) {
    Rectangle r(Point(0, 0), 4.0, 3.0);
    EXPECT_TRUE(r.containsPoint(Point(2.0, 1.5)));
    EXPECT_FALSE(r.containsPoint(Point(-1.0, 0.0)));
}


TEST(TriangleTest, Perimeter) {
    Triangle t(Point(0, 0), Point(3, 0), Point(0, 4));
    EXPECT_NEAR(t.perimeter(), 3.0 + 4.0 + 5.0, 1e-9);
}

TEST(TriangleTest, Area) {
    Triangle t(Point(0, 0), Point(4, 0), Point(0, 3));
    EXPECT_NEAR(t.area(), 6.0, 1e-9);
}

TEST(TriangleTest, ContainsPoint) {
    Triangle t(Point(0, 0), Point(2, 0), Point(0, 2));
    EXPECT_TRUE(t.containsPoint(Point(0.5, 0.5)));
    EXPECT_FALSE(t.containsPoint(Point(3, 3)));
}