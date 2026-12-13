// Direct least-squares ellipse fit (constraint 4AC - B^2 > 0), following the
// published method of Fitzgibbon et al. in the stable form of Halir & Flusser.
#ifndef ELLIPSE_FITTER_H
#define ELLIPSE_FITTER_H
#include <vector>
#include "Geometry.h"

class EllipseFitter {
public:
    // Returns false for fewer than 5 points or a degenerate configuration.
    static bool fit(const std::vector<Point2>& points, EllipseShape& result);
};
#endif
