#define GLEW_STATIC
#define FREEGLUT_STATIC
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <cstdio>
#include <cstdlib>

void task1_init(); void task1_draw();
void task2_init(); void task2_draw();
void task3_init(); void task3_draw();
void task4_init(); void task4_draw();

static void (*g_init)() = nullptr;
static void (*g_draw)() = nullptr;

static void display() {
    glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    g_draw();
    glutSwapBuffers();
}

static void keyboard(unsigned char key, int, int) {
    if (key == 27) exit(0);
}

int main(int argc, char** argv) {
    int task = 1;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitContextVersion(3, 3);
    glutInitContextProfile(GLUT_CORE_PROFILE);
    glutInitWindowSize(900, 900);
    glutCreateWindow("Lab 11 - 2D shapes");

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "glewInit failed\n");
        return 1;
    }

    switch (task) {
    case 1: g_init = task1_init; g_draw = task1_draw; break;
    //case 2: g_init = task2_init; g_draw = task2_draw; break;
    //case 3: g_init = task3_init; g_draw = task3_draw; break;
    //case 4: g_init = task4_init; g_draw = task4_draw; break;
    default:
        fprintf(stderr, "Usage: %s <1|2|3|4>\n", argv[0]);
        return 1;
    }

    g_init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}