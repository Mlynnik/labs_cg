#include <cstdio>
#include <cctype>
#include <algorithm>
#include <exception>
#include "common.h"

// Задание 1
void task1_init();
void task1_draw();
void task1_key(unsigned char key);
void task1_release();

// Задание 2
void task2_init();
void task2_draw();
void task2_key(unsigned char key);
void task2_release();

// Задание 3
void task3_init();
void task3_draw();
void task3_key(unsigned char key);
void task3_release();

// Задание 4
void task4_init();
void task4_draw();
void task4_key(unsigned char key);
void task4_release();

// Структура для хранения функций задания
struct Task {
    void (*init)();
    void (*draw)();
    void (*key)(unsigned char);
    void (*release)();

    const char* title;
};

// Массив всех заданий
static Task tasks[] = {
    { task1_init, task1_draw, task1_key, task1_release, "Task 1 - Gradient tetrahedron" },
    //{ task2_init, task2_draw, task2_key, task2_release, "Task 2 - Texture and color" },
    //{ task3_init, task3_draw, task3_key, task3_release, "Task 3 - Two textures" },
    //{ task4_init, task4_draw, task4_key, task4_release, "Task 4 - Gradient circle" }
};

static int currentTask = 0;
static bool released = false;

// Освобождение ресурсов
static void cleanup() {
    if (released)
        return;

    glUseProgram(0);

    for (auto& task : tasks) {
        task.release();
    }

    released = true;
}

// Отрисовка
static void display() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    tasks[currentTask].draw();

    glutSwapBuffers();
}

// Изменение размера окна
static void reshape(int width, int height) {
    int size = std::min(width, height);

    glViewport((width - size) / 2, (height - size) / 2, size, size);

    glutPostRedisplay();
}

// Обработка клавиатуры
static void keyboard(unsigned char key, int, int) {
    if (key == 27) {
        cleanup();
        glutLeaveMainLoop();
        return;
    }

    // Переключение между заданиями
    if (key >= '1' && key <= '4') {
        currentTask = key - '1';
        glutSetWindowTitle(tasks[currentTask].title);
    }
    else {
        key = static_cast<unsigned char>(std::tolower(key));
        tasks[currentTask].key(key);
    }

    glutPostRedisplay();
}

int main(int argc, char** argv) {
    // Инициализация FreeGLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitContextVersion(3, 3);
    glutInitContextProfile(GLUT_CORE_PROFILE);
    glutInitWindowSize(800, 800);
    glutCreateWindow(tasks[currentTask].title);

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    // Инициализация GLEW
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK) {
        printf("GLEW initialization failed\n");
        return 1;
    }

    glGetError();

    // Проверка глубины
    glEnable(GL_DEPTH_TEST);

    // Инициализация всех заданий
    try {
        for (auto& task : tasks) {
            task.init();
        }
    }
    catch (const std::exception& e) {
        printf("Error: %s\n", e.what());
        cleanup();
        return 1;
    }

    // Назначение функций обратного вызова
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutCloseFunc(cleanup);

    printf("1 - Gradient tetrahedron\n");
    printf("2 - Texture and color\n");
    printf("3 - Two textures\n");
    printf("4 - Gradient circle\n");
    printf("R - Reset\n");
    printf("ESC - Exit\n");

    glutMainLoop();

    return 0;
}