// Least-squares circle fit minimising the true (geometric) distances.
#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H
#include <vector>
#include "Geometry.h"

class CircleFitter {
public:
    // Returns false for fewer than 3 points or collinear points.
    static bool fit(const std::vector<Point2>& points, Circle& result);
};
#endif
