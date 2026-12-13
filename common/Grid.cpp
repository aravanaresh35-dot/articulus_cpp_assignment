#include "Grid.h"

Grid::Grid(int columns, int rows, const Point2& origin, double spacing)
    : columns_(columns), rows_(rows), origin_(origin), spacing_(spacing),
      selected_(columns * rows, 0) {}

bool Grid::contains(int column, int row) const {
    return column >= 0 && column < columns_ && row >= 0 && row < rows_;
}

Point2 Grid::position(int index) const {
    return Point2(origin_.x + (index % columns_) * spacing_,
                  origin_.y + (index / columns_) * spacing_);
}

Point2 Grid::toGridSpace(const Point2& canvas) const {
    return Point2((canvas.x - origin_.x) / spacing_,
                  (canvas.y - origin_.y) / spacing_);
}

int Grid::pick(const Point2& canvas, double maxDistance) const {
    const Point2 g = toGridSpace(canvas);
    const int column = static_cast<int>(std::floor(g.x + 0.5));
    const int row = static_cast<int>(std::floor(g.y + 0.5));
    if (!contains(column, row)) return -1;
    const int index = indexOf(column, row);
    return distance(canvas, position(index)) <= maxDistance ? index : -1;
}

void Grid::clear() { selected_.assign(selected_.size(), 0); }

std::vector<Point2> Grid::selectedPositions() const {
    std::vector<Point2> points;
    for (int i = 0; i < size(); ++i)
        if (selected_[i]) points.push_back(position(i));
    return points;
}
