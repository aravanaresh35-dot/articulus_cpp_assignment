// Console tests for the algorithms (no window or OpenGL needed).
#include <cstdio>
#include <cstdlib>
#include <set>
#include "CircleFitter.h"
#include "CircleRasterizer.h"
#include "EllipseFitter.h"
#include "Grid.h"

static int failures = 0;
#define CHECK(c) do { if (!(c)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)

static double uniform(double low, double high) {
    return low + (high - low) * std::rand() / RAND_MAX;
}

// Circles fully inside the grid: points are close to the circle and form one
// 8-connected ring.
static void testRasterizer() {
    const Grid grid(20, 20, Point2(35, 35), 30);
    std::srand(1);
    for (int trial = 0; trial < 100000; ++trial) {
        const double r = uniform(1.0, 9.0);
        const Point2 c(uniform(r, 19 - r), uniform(r, 19 - r));
        const Circle circle(Point2(35 + 30 * c.x, 35 + 30 * c.y), 30 * r);
        const std::vector<int> points = CircleRasterizer::rasterize(grid, circle);
        CHECK(!points.empty());
        for (size_t i = 0; i < points.size(); ++i)
            CHECK(std::fabs(distance(grid.position(points[i]), circle.center) - circle.radius)
                  <= 0.5 * 30 + 1e-9);
        std::set<int> unvisited(points.begin(), points.end());
        std::vector<int> stack(1, points[0]);
        unvisited.erase(points[0]);
        while (!stack.empty()) {
            const int at = stack.back();
            stack.pop_back();
            for (int dy = -1; dy <= 1; ++dy)
                for (int dx = -1; dx <= 1; ++dx) {
                    const int x = at % 20 + dx, y = at / 20 + dy;
                    if (grid.contains(x, y) && unvisited.erase(grid.indexOf(x, y)))
                        stack.push_back(grid.indexOf(x, y));
                }
        }
        CHECK(unvisited.empty());
        if (failures) return;
    }
    CHECK(CircleRasterizer::rasterize(grid, Circle(Point2(100, 100), 0)).empty());
    CHECK(CircleRasterizer::rasterize(grid, Circle(Point2(50, 50), 3)).size() <= 1);
    CircleRasterizer::rasterize(grid, Circle(Point2(100, 100), 1e12));  // must not crash
}

static void testCircleFitter() {
    Circle out;
    std::vector<Point2> p;
    CHECK(!CircleFitter::fit(p, out));
    p.push_back(Point2(0, 0));
    p.push_back(Point2(30, 30));
    CHECK(!CircleFitter::fit(p, out));
    p.push_back(Point2(60, 60));
    CHECK(!CircleFitter::fit(p, out));  // collinear
    p.clear();
    for (int i = 0; i < 4; ++i)  // short arc of a known circle
        p.push_back(Point2(300 + 200 * std::cos(0.2 * i), 250 + 200 * std::sin(0.2 * i)));
    CHECK(CircleFitter::fit(p, out));
    CHECK(distance(out.center, Point2(300, 250)) < 1e-4 && std::fabs(out.radius - 200) < 1e-4);
}

static void testEllipseFitter() {
    std::srand(2);
    for (int trial = 0; trial < 10000; ++trial) {
        const Point2 c(uniform(100, 500), uniform(100, 500));
        const double a = uniform(40, 250), b = uniform(40, 250), t = uniform(-1.5, 1.5);
        const int n = 5 + trial % 8;
        std::vector<Point2> p;
        for (int i = 0; i < n; ++i) {
            const double s = 2 * kPi * (i + uniform(0, 0.5)) / n;
            const double x = a * std::cos(s), y = b * std::sin(s);
            p.push_back(Point2(c.x + x * std::cos(t) - y * std::sin(t),
                               c.y + x * std::sin(t) + y * std::cos(t)));
        }
        EllipseShape e;
        CHECK(EllipseFitter::fit(p, e));
        CHECK(distance(e.center, c) < 1e-3);
        CHECK(std::fabs(std::max(e.semiAxisA, e.semiAxisB) - std::max(a, b)) < 1e-3);
        CHECK(std::fabs(std::min(e.semiAxisA, e.semiAxisB) - std::min(a, b)) < 1e-3);
        if (failures) return;
    }
    // Perfectly symmetric points on a circle.
    std::vector<Point2> p;
    for (int i = 0; i < 8; ++i)
        p.push_back(Point2(300 + 100 * std::cos(i * kPi / 4), 300 + 100 * std::sin(i * kPi / 4)));
    EllipseShape e;
    CHECK(EllipseFitter::fit(p, e) && std::fabs(e.semiAxisA - 100) < 1e-3
          && std::fabs(e.semiAxisB - 100) < 1e-3);
    p.clear();
    for (int i = 0; i < 6; ++i) p.push_back(Point2(30 * i, 30 * i));
    CHECK(!EllipseFitter::fit(p, e));  // collinear
}

int main() {
    testRasterizer();
    testCircleFitter();
    testEllipseFitter();
    std::printf(failures ? "%d FAILURES\n" : "All tests passed\n", failures);
    return failures ? 1 : 0;
}
