// A rectangular lattice of selectable points.
// "Canvas space" is measured in pixels; "grid space" in cell units,
// where integer coordinates (column, row) are exactly the grid points.
#ifndef GRID_H
#define GRID_H
#include <vector>
#include "Geometry.h"

class Grid {
public:
    Grid(int columns, int rows, const Point2& origin, double spacing);

    int columns() const { return columns_; }
    int rows() const { return rows_; }
    int size() const { return columns_ * rows_; }
    double spacing() const { return spacing_; }

    int indexOf(int column, int row) const { return row * columns_ + column; }
    bool contains(int column, int row) const;
    Point2 position(int index) const;  // canvas coordinates
    Point2 toGridSpace(const Point2& canvas) const;

    // Index of the point within maxDistance pixels of 'canvas', or -1. O(1).
    int pick(const Point2& canvas, double maxDistance) const;

    bool isSelected(int index) const { return selected_[index] != 0; }
    void select(int index) { selected_[index] = 1; }
    void toggle(int index) { selected_[index] = selected_[index] ? 0 : 1; }
    void clear();
    std::vector<Point2> selectedPositions() const;

private:
    int columns_, rows_;
    Point2 origin_;
    double spacing_;
    std::vector<char> selected_;
};
#endif
