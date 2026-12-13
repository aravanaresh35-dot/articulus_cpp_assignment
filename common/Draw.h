// Small OpenGL drawing helpers and the shared visual style.
#ifndef DRAW_H
#define DRAW_H
#include <string>
#include <vector>
#include "Grid.h"

struct Color { float r, g, b; };

namespace Style {
const Color kGray  = { 0.70f, 0.70f, 0.70f };
const Color kBlue  = { 0.10f, 0.30f, 0.95f };
const Color kRed   = { 0.90f, 0.10f, 0.10f };
const Color kBlack = { 0.15f, 0.15f, 0.15f };
const float kThick = 4.0f;
const float kThin = 1.0f;
const float kPointSize = 8.0f;
}

namespace Draw {
void grid(const Grid& grid, float pointScale);
void ellipse(const EllipseShape& ellipse, const Color& color, float lineWidth);
void circle(const Circle& circle, const Color& color, float lineWidth);
void text(const Point2& at, const std::string& message);
}
#endif
