// Opens a single GLUT window and forwards its events to a Scene.
#ifndef GLUT_HOST_H
#define GLUT_HOST_H
#include "Scene.h"

namespace GlutHost {
// Never returns: the program exits when the window closes or on ESC.
void run(int argc, char** argv, const char* title, Scene& scene);
}
#endif
