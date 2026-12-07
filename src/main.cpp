// main.cpp - A Day at Cox's Bazar : A Bangladeshi Coastal Adventure
// Computer Graphics - Group 9 - Topic 16   (C++ / OpenGL / FreeGLUT)
#include <GL/freeglut.h>
#include "common.h"
#include "scene_manager.h"
#include "interaction.h"

static int lastMs = 0;

static void display() {
    glViewport(0, 0, app.winW, app.winH);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(app.vpX, app.vpY, app.vpW, app.vpH);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    sceneDraw();
    glutSwapBuffers();
}

// keep the 1000 x 600 aspect ratio (black bars if the window shape differs)
static void reshape(int w, int h) {
    if (h < 1) h = 1;
    app.winW = w; app.winH = h;
    float target = (float)WORLD_W / WORLD_H, cur = (float)w / h;
    if (cur > target) { app.vpH = h; app.vpW = (int)(h * target); }
    else              { app.vpW = w; app.vpH = (int)(w / target); }
    app.vpX = (w - app.vpW) / 2;
    app.vpY = (h - app.vpH) / 2;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WORLD_W, 0, WORLD_H);
    glMatrixMode(GL_MODELVIEW);
}

static void timer(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastMs) / 1000.0f;
    lastMs = now;
    if (dt > 0.05f) dt = 0.05f;
    sceneUpdate(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
#if USE_MSAA
    glutSetOption(GLUT_MULTISAMPLE, 4);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_MULTISAMPLE);
#else
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
#endif
    glutInitWindowSize(WORLD_W, WORLD_H);
    glutInitWindowPosition(100, 60);
    glutCreateWindow("A Day at Cox's Bazar - Group 9 - Topic 16");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
#if USE_MSAA
    glEnable(GL_MULTISAMPLE);
#endif

    sceneInit();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardCallback);
    glutSpecialFunc(specialCallback);
    glutMouseFunc(mouseCallback);
    lastMs = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timer, 0);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    glutMainLoop();
    return 0;
}
