#include "CircleRasterizer.h"
#include <algorithm>

namespace {

int roundToInt(double v) { return static_cast<int>(std::floor(v + 0.5)); }

// Walks the grid lines along one axis ("major") where the circle is flatter
// than 45 degrees, and picks the nearest point on each line for both arcs.
// swapAxes == false: major = columns. swapAxes == true: major = rows.
void sampleArcs(const Grid& grid, const Point2& center, double radius,
                bool swapAxes, std::vector<int>& result) {
    const double majorCenter = swapAxes ? center.y : center.x;
    const double minorCenter = swapAxes ? center.x : center.y;
    const int majorCount = swapAxes ? grid.rows() : grid.columns();
    const double halfSpan = radius / std::sqrt(2.0);  // reach of a 45 degree arc

    // Clamp in floating point first so that huge radii cannot overflow int.
    const double low = std::max(0.0, std::floor(majorCenter - halfSpan + 0.5));
    const double high = std::min(majorCount - 1.0,
                                 std::floor(majorCenter + halfSpan + 0.5));
    if (low > high) return;

    for (int major = static_cast<int>(low); major <= static_cast<int>(high); ++major) {
        const double offset = major - majorCenter;
        const double squared = radius * radius - offset * offset;
        if (squared < 0.0) continue;  // the circle does not reach this line
        const double half = std::sqrt(squared);
        for (int side = -1; side <= 1; side += 2) {
            const int minor = roundToInt(minorCenter + side * half);
            const int column = swapAxes ? minor : major;
            const int row = swapAxes ? major : minor;
            if (grid.contains(column, row))
                result.push_back(grid.indexOf(column, row));
        }
    }
}

// Circles much smaller than a cell may cross no grid line: use the single
// point closest to the circumference, provided it is within one cell.
int closestToCircumference(const Grid& grid, const Point2& center, double radius) {
    int best = -1;
    double bestError = 1.0;
    for (int i = 0; i < grid.size(); ++i) {
        const Point2 p(i % grid.columns(), i / grid.columns());
        const double error = std::fabs(distance(p, center) - radius);
        if (error <= bestError) { bestError = error; best = i; }
    }
    return best;
}

}  // namespace

std::vector<int> CircleRasterizer::rasterize(const Grid& grid, const Circle& circle) {
    std::vector<int> result;
    if (circle.radius <= 0.0) return result;

    const Point2 center = grid.toGridSpace(circle.center);
    const double radius = circle.radius / grid.spacing();
    sampleArcs(grid, center, radius, false, result);
    sampleArcs(grid, center, radius, true, result);

    if (result.empty()) {
        const int index = closestToCircumference(grid, center, radius);
        if (index >= 0) result.push_back(index);
    }
    std::sort(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    return result;
}
