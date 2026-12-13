// Interface between the window system and an application.
// All coordinates are canvas coordinates (origin at the top left).
#ifndef SCENE_H
#define SCENE_H
#include <string>
#include "Draw.h"

namespace Layout {
const double kCanvasSize = 640.0;
const int kGridDimension = 20;
const double kSpacing = 30.0;
const double kMargin = (kCanvasSize - (kGridDimension - 1) * kSpacing) / 2.0;
}

class Scene {
public:
    Scene() : grid_(Layout::kGridDimension, Layout::kGridDimension,
                    Point2(Layout::kMargin, Layout::kMargin), Layout::kSpacing) {}
    virtual ~Scene() {}
    virtual void mousePressed(const Point2&) {}
    virtual void mouseDragged(const Point2&) {}
    virtual void mouseReleased(const Point2&) {}
    virtual void keyPressed(unsigned char) {}
    virtual void render(float pointScale) const = 0;

protected:
    Grid grid_;
};
#endif
