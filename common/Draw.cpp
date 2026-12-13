#include "Draw.h"
#include <algorithm>
#include "GlHeaders.h"

namespace {
void setColor(const Color& c) { glColor3f(c.r, c.g, c.b); }
}

namespace Draw {

void grid(const Grid& g, float pointScale) {
    glPointSize(Style::kPointSize * pointScale);
    glBegin(GL_POINTS);
    for (int i = 0; i < g.size(); ++i) {
        setColor(g.isSelected(i) ? Style::kBlue : Style::kGray);
        const Point2 p = g.position(i);
        glVertex2d(p.x, p.y);
    }
    glEnd();
}

void ellipse(const EllipseShape& e, const Color& color, float lineWidth) {
    // More segments for larger curves so that they stay smooth.
    const double longest = std::max(e.semiAxisA, e.semiAxisB);
    const int segments = static_cast<int>(std::max(90.0, std::min(2000.0, longest)));
    const double c = std::cos(e.angle), s = std::sin(e.angle);
    setColor(color);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double t = 2.0 * kPi * i / segments;
        const double x = e.semiAxisA * std::cos(t), y = e.semiAxisB * std::sin(t);
        glVertex2d(e.center.x + x * c - y * s, e.center.y + x * s + y * c);
    }
    glEnd();
}

void circle(const Circle& source, const Color& color, float lineWidth) {
    EllipseShape e;
    e.center = source.center;
    e.semiAxisA = e.semiAxisB = source.radius;
    ellipse(e, color, lineWidth);
}

void text(const Point2& at, const std::string& message) {
    setColor(Style::kBlack);
    glRasterPos2d(at.x, at.y);
    for (size_t i = 0; i < message.size(); ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, message[i]);
}

}  // namespace Draw
