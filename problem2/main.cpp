// Problem 2: toggle points, then fit a circle (G) or an ellipse (E).
#include <cctype>
#include "CircleFitter.h"
#include "EllipseFitter.h"
#include "GlutHost.h"

class FitScene : public Scene {
public:
    FitScene() : shape_(kNone) { reset(); }

    virtual void mousePressed(const Point2& p) {
        const int index = grid_.pick(p, grid_.spacing() * 0.45);
        if (index < 0) return;
        grid_.toggle(index);
        shape_ = kNone;  // a fit for the old selection would be misleading
        message_ = kHelp;
    }

    virtual void keyPressed(unsigned char key) {
        switch (std::tolower(key)) {
        case 'g':
            shape_ = CircleFitter::fit(grid_.selectedPositions(), circle_) ? kCircle : kNone;
            message_ = shape_ == kCircle ? kHelp
                : "Circle needs at least 3 points that are not on one line.";
            break;
        case 'e':
            shape_ = EllipseFitter::fit(grid_.selectedPositions(), ellipse_) ? kEllipse : kNone;
            message_ = shape_ == kEllipse ? kHelp
                : "Ellipse needs at least 5 well-spread points.";
            break;
        case 'c':
            reset();
            break;
        }
    }

    virtual void render(float pointScale) const {
        if (shape_ == kCircle) Draw::circle(circle_, Style::kBlue, Style::kThick);
        if (shape_ == kEllipse) Draw::ellipse(ellipse_, Style::kRed, Style::kThick);
        Draw::grid(grid_, pointScale);
        Draw::text(Point2(12, 18), message_);
    }

private:
    enum Shape { kNone, kCircle, kEllipse };
    static const char* const kHelp;

    void reset() {
        grid_.clear();
        shape_ = kNone;
        message_ = kHelp;
    }

    Shape shape_;
    Circle circle_;
    EllipseShape ellipse_;
    std::string message_;
};

const char* const FitScene::kHelp =
    "Click: toggle point   G: circle   E: ellipse   C: clear   ESC: quit";

int main(int argc, char** argv) {
    FitScene scene;
    GlutHost::run(argc, argv, "Problem 2 - Best Fit", scene);
    return 0;
}
