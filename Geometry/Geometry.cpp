#include <iostream>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <stdexcept>
#include <algorithm>

using fType = double;

class Vector {
public:
    fType dx, dy;

    Vector(fType dx = 0.0, fType dy = 0.0) : dx(dx), dy(dy) {}

    Vector operator+(const Vector& other) const {
        return Vector(dx + other.dx, dy + other.dy);
    }

    Vector operator-(const Vector& other) const {
        return Vector(dx - other.dx, dy - other.dy);
    }

    Vector operator*(fType scalar) const {
        return Vector(dx * scalar, dy * scalar);
    }

    Vector operator/(fType scalar) const {
        if (scalar == 0.0) {
            return Vector(0.0, 0.0);
        }
        return Vector(dx / scalar, dy / scalar);
    }

    bool operator==(const Vector& other) const {
        fType eps = 1e-9;
        return (std::abs(dx - other.dx) < eps) && (std::abs(dy - other.dy) < eps);
    }

    bool operator!=(const Vector& other) const {
        return !(*this == other);
    }

    fType length() const {
        return std::sqrt(dx * dx + dy * dy);
    }

    Vector normalized() const {
        fType len = length();
        if (len == 0.0) {
            return Vector(0.0, 0.0);
        }
        return Vector(dx / len, dy / len);
    }

    fType dotProduct(const Vector& other) const {
        return dx * other.dx + dy * other.dy;
    }

    fType crossProduct(const Vector& other) const {
        return dx * other.dy - dy * other.dx;
    }

    fType getX() const {
        return dx;
    }

    fType getY() const {
        return dy;
    }
};

class Point {
public:
    fType x, y;

    Point(fType x = 0.0, fType y = 0.0) : x(x), y(y) {}

    Point(const Vector& v) : x(v.dx), y(v.dy) {}

    Point operator+(const Vector& v) const {
        return Point(x + v.dx, y + v.dy);
    }

    Point operator-(const Vector& v) const {
        return Point(x - v.dx, y - v.dy);
    }

    Vector operator-(const Point& other) const {
        return Vector(x - other.x, y - other.y);
    }

    bool operator==(const Point& other) const {
        fType eps = 1e-9;
        return (std::abs(x - other.x) < eps) && (std::abs(y - other.y) < eps);
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    fType distanceTo(const Point& other) const {
        Vector diff = *this - other;
        return diff.length();
    }

    fType getX() const {
        return x;
    }

    fType getY() const {
        return y;
    }

    Point rotate(const Point& center, fType angle) const {
        Vector toPoint = *this - center;
        fType cosA = std::cos(angle);
        fType sinA = std::sin(angle);
        fType newX = toPoint.dx * cosA - toPoint.dy * sinA;
        fType newY = toPoint.dx * sinA + toPoint.dy * cosA;
        return Point(center.x + newX, center.y + newY);
    }

    Point translate(const Vector& v) const {
        return *this + v;
    }
};

class Shape {
public:
    virtual double perimeter() const = 0;
    virtual double area() const = 0;
    virtual bool containsPoint(const Point& p) const = 0;
    virtual void translate(const Vector& v) = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    Point center;
    fType radius;

    Circle(const Point& center, fType radius) : center(center), radius(radius) {
        if (radius <= 0.0) {
            throw std::invalid_argument("Radius must be positive");
        }
    }

    double perimeter() const override {
        return 2.0 * M_PI * radius;
    }

    double area() const override {
        return M_PI * radius * radius;
    }

    bool containsPoint(const Point& p) const override {
        fType dist = center.distanceTo(p);
        return dist <= radius;
    }

    void translate(const Vector& v) override {
        center = center + v;
    }
};

class Rectangle : public Shape {
public:
    Point bottomLeft;
    fType width, height;

    Rectangle(const Point& bottomLeft, fType width, fType height)
        : bottomLeft(bottomLeft), width(width), height(height) {
        if (width <= 0.0 || height <= 0.0) {
            throw std::invalid_argument("Width and height must be positive");
        }
    }

    double perimeter() const override {
        return 2.0 * (width + height);
    }

    double area() const override {
        return width * height;
    }

    bool containsPoint(const Point& p) const override {
        fType right = bottomLeft.x + width;
        fType top = bottomLeft.y + height;
        return (p.x >= bottomLeft.x && p.x <= right &&
            p.y >= bottomLeft.y && p.y <= top);
    }

    void translate(const Vector& v) override {
        bottomLeft = bottomLeft + v;
    }
};

class Triangle : public Shape {
public:
    Point p1, p2, p3;

    Triangle(const Point& p1, const Point& p2, const Point& p3)
        : p1(p1), p2(p2), p3(p3) {
        Vector v1 = p2 - p1;
        Vector v2 = p3 - p1;
        fType cross = v1.crossProduct(v2);
        if (std::abs(cross) < 1e-9) {
            throw std::invalid_argument("Triangle is degenerate (points are collinear)");
        }
    }

    double perimeter() const override {
        fType side1 = p1.distanceTo(p2);
        fType side2 = p2.distanceTo(p3);
        fType side3 = p3.distanceTo(p1);
        return side1 + side2 + side3;
    }

    double area() const override {
        Vector v1 = p2 - p1;
        Vector v2 = p3 - p1;
        fType cross = v1.crossProduct(v2);
        return 0.5 * std::abs(cross);
    }

    bool containsPoint(const Point& p) const override {
        double areaTotal = this->area();
        double area1 = Triangle(p, p1, p2).area();
        double area2 = Triangle(p, p2, p3).area();
        double area3 = Triangle(p, p3, p1).area();
        double areaSum = area1 + area2 + area3;
        fType eps = 1e-9;
        return std::abs(areaSum - areaTotal) < eps;
    }

    void translate(const Vector& v) override {
        p1 = p1 + v;
        p2 = p2 + v;
        p3 = p3 + v;
    }
};

