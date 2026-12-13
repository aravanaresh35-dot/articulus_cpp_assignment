// Basic geometric types shared by both applications.
#ifndef GEOMETRY_H
#define GEOMETRY_H
#include <cmath>

struct Point2 {
    double x, y;
    Point2() : x(0.0), y(0.0) {}
    Point2(double px, double py) : x(px), y(py) {}
};

struct Circle {
    Point2 center;
    double radius;
    Circle() : radius(0.0) {}
    Circle(const Point2& c, double r) : center(c), radius(r) {}
};

struct EllipseShape {
    Point2 center;
    double semiAxisA, semiAxisB;  // semi-axis lengths
    double angle;                 // rotation of axis A, radians
    EllipseShape() : semiAxisA(0.0), semiAxisB(0.0), angle(0.0) {}
};

const double kPi = 3.14159265358979323846;

inline double distance(const Point2& a, const Point2& b) {
    const double dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}
#endif
