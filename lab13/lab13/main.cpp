#include "common.h"
#include <GL/freeglut.h>
#include <cstdio>
#include <cctype>
#include <algorithm>
#include <exception>

static int windowWidth = 1000;
static int windowHeight = 800;
static int lastTime = 0;

static bool paused = false;
static bool released = false;

static void cleanup() {
    if (released) {
        return;
    }

    glUseProgram(0);
    task2_release();

    released = true;
}

static void display() {
    glClearColor(0.03f, 0.04f, 0.08f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Получение матриц камеры
    glm::mat4 view = getViewMatrix();
    glm::mat4 projection = getProjectionMatrix(windowWidth, windowHeight);

    // Отрисовка солнечной системы
    task2_draw(view, projection);

    glutSwapBuffers();
}

static void reshape(int width, int height) {
    windowWidth = std::max(width, 1);
    windowHeight = std::max(height, 1);

    glViewport(0, 0, windowWidth, windowHeight);

    glutPostRedisplay();
}

static void timer(int value) {
    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    float deltaTime = (currentTime - lastTime) / 1000.0f;

    lastTime = currentTime;

    if (!paused) {
        task3_update(deltaTime);
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

static void keyboard(unsigned char key, int, int) {
    if (key == 27) {
        cleanup();
        glutLeaveMainLoop();
        return;
    }

    if (key == ' ') {
        paused = !paused;
    }
    else {
        key = static_cast<unsigned char>(std::tolower(key));
        task4_key(key);
    }

    glutPostRedisplay();
}

static void special(int key, int, int) {
    task4_special(key);

    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitContextVersion(3, 3);
    glutInitContextProfile(GLUT_CORE_PROFILE);

    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Lab 13 - Solar System");

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK) {
        printf("GLEW initialization failed\n");
        return 1;
    }

    glGetError();

    glEnable(GL_DEPTH_TEST);

    try {
        task3_init();
        task2_init();
    }
    catch (const std::exception& e) {
        printf("Error: %s\n", e.what());
        cleanup();
        return 1;
    }

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutCloseFunc(cleanup);

    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timer, 0);

    printf("Lab 13 - Solar System\n");
    printf("W/S - Forward/Backward\n");
    printf("A/D - Left/Right\n");
    printf("Q/E - Up/Down\n");
    printf("Arrow keys - Camera rotation\n");
    printf("Space - Pause/Resume\n");
    printf("R - Reset camera\n");
    printf("ESC - Exit\n");

    glutMainLoop();

    return 0;
}