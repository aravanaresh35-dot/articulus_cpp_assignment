#ifndef GL_HEADERS_H
#define GL_HEADERS_H
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX   // keep std::min / std::max usable
#endif
#include "glut.h"      // the header shipped with the skeleton project
#else
#include <GL/glut.h>
#endif
#endif
