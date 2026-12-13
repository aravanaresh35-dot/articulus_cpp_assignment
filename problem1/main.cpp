// Problem 1: click and drag to rasterize a circle onto the grid.
#include <algorithm>
#include "CircleRasterizer.h"
#include "GlutHost.h"

class RasterScene : public Scene {
public:
    RasterScene() : dragging_(false), hasResult_(false), innerRadius_(0), outerRadius_(0) {}

    virtual void mousePressed(const Point2& p) {
        grid_.clear();
        hasResult_ = false;
        dragging_ = true;
        circle_ = Circle(p, 0.0);  // exact position: never snapped to the grid
    }

    virtual void mouseDragged(const Point2& p) {
        if (dragging_) circle_.radius = distance(circle_.center, p);
    }

    virtual void mouseReleased(const Point2& p) {
        if (!dragging_) return;
        mouseDragged(p);
        dragging_ = false;
        const std::vector<int> points = CircleRasterizer::rasterize(grid_, circle_);
        hasResult_ = !points.empty();
        for (size_t i = 0; i < points.size(); ++i) {
            grid_.select(points[i]);
            const double d = distance(circle_.center, grid_.position(points[i]));
            innerRadius_ = i == 0 ? d : std::min(innerRadius_, d);
            outerRadius_ = i == 0 ? d : std::max(outerRadius_, d);
        }
    }

    virtual void render(float pointScale) const {
        if (dragging_) Draw::circle(circle_, Style::kBlack, Style::kThin);
        if (hasResult_) {
            Draw::circle(circle_, Style::kBlue, Style::kThick);
            Draw::circle(Circle(circle_.center, innerRadius_), Style::kRed, Style::kThin);
            Draw::circle(Circle(circle_.center, outerRadius_), Style::kRed, Style::kThin);
        }
        Draw::grid(grid_, pointScale);
        Draw::text(Point2(12, 18), "Drag with the left button to draw a circle. ESC quits.");
    }

private:
    bool dragging_, hasResult_;
    Circle circle_;
    double innerRadius_, outerRadius_;
};

int main(int argc, char** argv) {
    RasterScene scene;
    GlutHost::run(argc, argv, "Problem 1 - Circle Rasterization", scene);
    return 0;
}
