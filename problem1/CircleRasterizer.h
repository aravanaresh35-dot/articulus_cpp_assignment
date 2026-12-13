// Chooses the grid points that best represent a circle.
#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H
#include <vector>
#include "Grid.h"

class CircleRasterizer {
public:
    // 'circle' is given in canvas space and need not be centred on a grid
    // point. Returns sorted, unique grid indices. O(columns + rows).
    static std::vector<int> rasterize(const Grid& grid, const Circle& circle);
};
#endif
