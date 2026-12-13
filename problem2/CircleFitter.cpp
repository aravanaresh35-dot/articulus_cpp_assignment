#include "CircleFitter.h"
#include "LinearSolver.h"

namespace {

// Closed-form algebraic (Kasa) estimate, computed about the centroid.
bool algebraicFit(const std::vector<Point2>& points, Circle& circle) {
    const double n = static_cast<double>(points.size());
    Point2 mean;
    for (size_t i = 0; i < points.size(); ++i) { mean.x += points[i].x; mean.y += points[i].y; }
    mean.x /= n;
    mean.y /= n;

    double uu = 0, uv = 0, vv = 0, uuu = 0, vvv = 0, uvv = 0, vuu = 0;
    for (size_t i = 0; i < points.size(); ++i) {
        const double u = points[i].x - mean.x, v = points[i].y - mean.y;
        uu += u * u;  uv += u * v;  vv += v * v;
        uuu += u * u * u;  vvv += v * v * v;
        uvv += u * v * v;  vuu += v * u * u;
    }
    // Collinear (or coincident) points make this determinant vanish.
    const double spread = uu + vv;
    if (uu * vv - uv * uv <= 1e-10 * spread * spread) return false;

    double a[2][2] = { { uu, uv }, { uv, vv } };
    double b[2] = { 0.5 * (uuu + uvv), 0.5 * (vvv + vuu) };
    double c[2];
    if (!solveLinearSystem<2>(a, b, c)) return false;

    circle.center = Point2(c[0] + mean.x, c[1] + mean.y);
    circle.radius = std::sqrt(c[0] * c[0] + c[1] * c[1] + spread / n);
    return true;
}

double squaredError(const std::vector<Point2>& points, const Circle& circle) {
    double sum = 0.0;
    for (size_t i = 0; i < points.size(); ++i) {
        const double e = distance(points[i], circle.center) - circle.radius;
        sum += e * e;
    }
    return sum;
}

// Levenberg-Marquardt refinement of (centre x, centre y, radius).
void refine(const std::vector<Point2>& points, Circle& circle) {
    const int kMaxIterations = 100;
    double lambda = 1e-3;
    double error = squaredError(points, circle);

    for (int iteration = 0; iteration < kMaxIterations; ++iteration) {
        double jtj[3][3] = {};
        double jte[3] = {};
        for (size_t i = 0; i < points.size(); ++i) {
            const double d = distance(points[i], circle.center);
            if (d <= 0.0) continue;
            const double j[3] = { (circle.center.x - points[i].x) / d,
                                  (circle.center.y - points[i].y) / d, -1.0 };
            const double e = d - circle.radius;
            for (int r = 0; r < 3; ++r) {
                jte[r] -= j[r] * e;
                for (int c = 0; c < 3; ++c) jtj[r][c] += j[r] * j[c];
            }
        }
        for (int k = 0; k < 3; ++k) jtj[k][k] *= 1.0 + lambda;

        double step[3];
        if (!solveLinearSystem<3>(jtj, jte, step)) return;
        const Circle candidate(Point2(circle.center.x + step[0], circle.center.y + step[1]),
                               circle.radius + step[2]);
        const double candidateError = squaredError(points, candidate);
        if (candidate.radius > 0.0 && candidateError < error) {
            const bool converged = error - candidateError < 1e-12 * error;
            circle = candidate;
            error = candidateError;
            lambda *= 0.1;
            if (converged) return;
        } else {
            lambda *= 10.0;
            if (lambda > 1e10) return;
        }
    }
}

}  // namespace

bool CircleFitter::fit(const std::vector<Point2>& points, Circle& result) {
    if (points.size() < 3 || !algebraicFit(points, result)) return false;
    refine(points, result);
    return true;
}
