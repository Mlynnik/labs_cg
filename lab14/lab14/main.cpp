#include "common.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <exception>
#include <stdexcept>

static int width = 1100, height = 750;
static bool cleaned = false;

static void cleanup()
{
    if (cleaned) return;

    freeScene();
    freeLighting();

    cleaned = true;
}

static void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    drawScene(width, height);

    glutSwapBuffers();
}

static void reshape(int w, int h)
{
    width = std::max(1, w);
    height = std::max(1, h);

    glViewport(0, 0, width, height);

    glutPostRedisplay();
}

static void keyboard(unsigned char key, int, int)
{
    if (key == 27)
    {
        glutLeaveMainLoop();
        return;
    }

    lightKey(static_cast<unsigned char>(std::tolower(key)));

    glutPostRedisplay();
}

static void special(int key, int, int)
{
    lightSpecial(key);

    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitContextVersion(3, 3);
    glutInitContextProfile(GLUT_CORE_PROFILE);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(width, height);

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    int window = glutCreateWindow("Lab 14");

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        glutDestroyWindow(window);
        return 1;
    }

    while (glGetError() != GL_NO_ERROR) {}

    glEnable(GL_DEPTH_TEST);

    glClearColor(0.055f, 0.065f, 0.09f, 1.0f);

    try
    {
        initScene();
        initLighting();

        if (glGetError() != GL_NO_ERROR)
            throw std::runtime_error("OpenGL initialization error");

        lightKey('1');

        glutDisplayFunc(display);
        glutReshapeFunc(reshape);
        glutKeyboardFunc(keyboard);
        glutSpecialFunc(special);
        glutCloseFunc(cleanup);

        glutMainLoop();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';

        cleanup();

        glutDestroyWindow(window);

        return 1;
    }

    if (glutGetWindow() != 0)
    {
        cleanup();
        glutDestroyWindow(window);
    }

    return 0;
}