#include "EllipseFitter.h"
#include "LinearSolver.h"

namespace {

const size_t kMinimumPoints = 5;

// Real roots of the characteristic polynomial of a 3x3 matrix.
int eigenvalues(const double m[3][3], double roots[3]) {
    const double trace = m[0][0] + m[1][1] + m[2][2];
    const double minors = m[0][0] * m[1][1] - m[0][1] * m[1][0]
                        + m[0][0] * m[2][2] - m[0][2] * m[2][0]
                        + m[1][1] * m[2][2] - m[1][2] * m[2][1];
    const double det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
                     - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
                     + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    // Substituting x = t + trace/3 gives t^3 + p t + q = 0.
    const double shift = trace / 3.0;
    const double p = minors - trace * shift;
    const double q = -2.0 * shift * shift * shift + shift * minors - det;
    const double discriminant = q * q / 4.0 + p * p * p / 27.0;

    if (discriminant > 0.0 || p >= 0.0) {
        const double s = std::sqrt(std::fabs(discriminant));
        roots[0] = std::cbrt(-q / 2.0 + s) + std::cbrt(-q / 2.0 - s) + shift;
        return 1;
    }
    const double amplitude = 2.0 * std::sqrt(-p / 3.0);
    double cosine = 3.0 * q / (p * amplitude);
    cosine = std::max(-1.0, std::min(1.0, cosine));
    const double theta = std::acos(cosine) / 3.0;
    for (int k = 0; k < 3; ++k)
        roots[k] = amplitude * std::cos(theta - 2.0 * kPi * k / 3.0) + shift;
    return 3;
}

// Null vector of (m - lambda I): the largest cross product of two of its rows.
bool eigenvector(const double m[3][3], double lambda, double v[3]) {
    double a[3][3];
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) a[r][c] = m[r][c] - (r == c ? lambda : 0.0);

    double best = 0.0;
    for (int i = 0; i < 3; ++i) {
        const double* u = a[i];
        const double* w = a[(i + 1) % 3];
        const double cross[3] = { u[1] * w[2] - u[2] * w[1],
                                  u[2] * w[0] - u[0] * w[2],
                                  u[0] * w[1] - u[1] * w[0] };
        const double norm = cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2];
        if (norm > best) {
            best = norm;
            for (int k = 0; k < 3; ++k) v[k] = cross[k] / std::sqrt(norm);
        }
    }
    return best > 0.0;
}

// Finds the conic k = {A,B,C,D,E,F} of the best-fit ellipse.
bool fitConic(const std::vector<Point2>& points, double k[6]) {
    double s1[3][3] = {}, s2[3][3] = {}, s3[3][3] = {};
    for (size_t i = 0; i < points.size(); ++i) {
        const double x = points[i].x, y = points[i].y;
        const double quad[3] = { x * x, x * y, y * y };
        const double lin[3] = { x, y, 1.0 };
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c) {
                s1[r][c] += quad[r] * quad[c];
                s2[r][c] += quad[r] * lin[c];
                s3[r][c] += lin[r] * lin[c];
            }
    }
    // t = -inverse(s3) * transpose(s2), solved one column at a time.
    double t[3][3];
    for (int col = 0; col < 3; ++col) {
        double a[3][3], b[3], x[3];
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) a[r][c] = s3[r][c];
            b[r] = -s2[col][r];
        }
        if (!solveLinearSystem<3>(a, b, x)) return false;  // collinear points
        for (int r = 0; r < 3; ++r) t[r][col] = x[r];
    }
    double m[3][3];
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) {
            m[r][c] = s1[r][c];
            for (int i = 0; i < 3; ++i) m[r][c] += s2[r][i] * t[i][c];
        }
    // Multiply by the inverse of the constraint matrix.
    double reduced[3][3];
    for (int c = 0; c < 3; ++c) {
        reduced[0][c] = m[2][c] / 2.0;
        reduced[1][c] = -m[1][c];
        reduced[2][c] = m[0][c] / 2.0;
    }
    double roots[3];
    const int count = eigenvalues(reduced, roots);
    for (int i = 0; i < count; ++i) {
        double v[3];
        if (!eigenvector(reduced, roots[i], v)) continue;
        if (4.0 * v[0] * v[2] - v[1] * v[1] <= 0.0) continue;  // not an ellipse
        for (int r = 0; r < 3; ++r) {
            k[r] = v[r];
            k[r + 3] = t[r][0] * v[0] + t[r][1] * v[1] + t[r][2] * v[2];
        }
        return true;
    }
    return false;
}

// Converts conic coefficients to centre, semi-axes and rotation.
bool toEllipse(const double k[6], EllipseShape& e) {
    const double A = k[0], B = k[1], C = k[2], D = k[3], E = k[4], F = k[5];
    const double den = B * B - 4.0 * A * C;
    if (den >= 0.0) return false;
    e.center = Point2((2.0 * C * D - B * E) / den, (2.0 * A * E - B * D) / den);
    const double valueAtCenter = F + (D * e.center.x + E * e.center.y) / 2.0;
    e.angle = 0.5 * std::atan2(B, A - C);
    const double c = std::cos(e.angle), s = std::sin(e.angle);
    const double squaredA = -valueAtCenter / (A * c * c + B * c * s + C * s * s);
    const double squaredB = -valueAtCenter / (A * s * s - B * c * s + C * c * c);
    if (!(squaredA > 0.0 && squaredB > 0.0)) return false;
    e.semiAxisA = std::sqrt(squaredA);
    e.semiAxisB = std::sqrt(squaredB);
    return true;
}

}  // namespace

bool EllipseFitter::fit(const std::vector<Point2>& points, EllipseShape& result) {
    if (points.size() < kMinimumPoints) return false;

    // Normalise (centroid at origin, unit RMS radius) for numerical stability.
    const double n = static_cast<double>(points.size());
    Point2 mean;
    for (size_t i = 0; i < points.size(); ++i) { mean.x += points[i].x / n; mean.y += points[i].y / n; }
    double scale = 0.0;
    for (size_t i = 0; i < points.size(); ++i) {
        const double d = distance(points[i], mean);
        scale += d * d / n;
    }
    scale = std::sqrt(scale);
    if (scale <= 0.0) return false;

    std::vector<Point2> normalized;
    for (size_t i = 0; i < points.size(); ++i)
        normalized.push_back(Point2((points[i].x - mean.x) / scale,
                                    (points[i].y - mean.y) / scale));

    double conic[6];
    EllipseShape e;
    if (!fitConic(normalized, conic) || !toEllipse(conic, e)) return false;
    // Reject needle-like results, which are effectively degenerate.
    const double longest = std::max(e.semiAxisA, e.semiAxisB);
    if (std::min(e.semiAxisA, e.semiAxisB) < 1e-4 * longest) return false;

    e.center = Point2(e.center.x * scale + mean.x, e.center.y * scale + mean.y);
    e.semiAxisA *= scale;
    e.semiAxisB *= scale;
    result = e;
    return true;
}
