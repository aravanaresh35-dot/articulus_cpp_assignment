#include "GlutHost.h"
#include <algorithm>
#include <cstdlib>
#include "GlHeaders.h"

namespace {

const unsigned char kEscape = 27;

// GLUT callbacks carry no user data, so this file keeps one private state.
struct HostState {
    Scene* scene;
    int viewX, viewY, viewSize;  // square viewport inside the window
    bool dragging;
} state = { 0, 0, 0, static_cast<int>(Layout::kCanvasSize), false };

Point2 toCanvas(int x, int y) {
    const double scale = Layout::kCanvasSize / state.viewSize;
    return Point2((x - state.viewX) * scale, (y - state.viewY) * scale);
}

void onDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    state.scene->render(static_cast<float>(state.viewSize / Layout::kCanvasSize));
    glutSwapBuffers();
}

void onReshape(int width, int height) {
    state.viewSize = std::max(1, std::min(width, height));
    state.viewX = (width - state.viewSize) / 2;
    state.viewY = (height - state.viewSize) / 2;
    glViewport(state.viewX, state.viewY, state.viewSize, state.viewSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, Layout::kCanvasSize, Layout::kCanvasSize, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void onMouse(int button, int buttonState, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) return;
    state.dragging = buttonState == GLUT_DOWN;
    if (state.dragging) state.scene->mousePressed(toCanvas(x, y));
    else state.scene->mouseReleased(toCanvas(x, y));
    glutPostRedisplay();
}

void onMotion(int x, int y) {
    if (!state.dragging) return;
    state.scene->mouseDragged(toCanvas(x, y));
    glutPostRedisplay();
}

void onKeyboard(unsigned char key, int, int) {
    if (key == kEscape) std::exit(0);
    state.scene->keyPressed(key);
    glutPostRedisplay();
}

}  // namespace

void GlutHost::run(int argc, char** argv, const char* title, Scene& scene) {
    state.scene = &scene;
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(state.viewSize, state.viewSize);
    glutCreateWindow(title);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(onDisplay);
    glutReshapeFunc(onReshape);
    glutMouseFunc(onMouse);
    glutMotionFunc(onMotion);
    glutKeyboardFunc(onKeyboard);
    glutMainLoop();
}
