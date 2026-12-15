#include "common.h"
#include <algorithm>

static GLuint program;
static Shape tetrahedron;

// Смещение по трём осям
static float offsetX = 0.0f;
static float offsetY = 0.0f;
static float offsetZ = 0.0f;

// Фрагментный шейдер
static const char* FS = R"(#version 330 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)";

void task1_init() {
    program = compileProgram(VS3D, FS);

    // Четыре вершины тетраэдра
    Vertex a = { -0.75f, -0.433f, -0.306f, 1, 0, 0, 0, 0 };
    Vertex b = { 0.75f, -0.433f, -0.306f, 0, 1, 0, 0, 0 };
    Vertex c = { 0.0f,   0.866f, -0.306f, 0, 0, 1, 0, 0 };
    Vertex d = { 0.0f,   0.0f,    0.919f, 1, 1, 1, 0, 0 };

    // Четыре треугольные грани
    std::vector<Vertex> vertices = {
        a, c, b,
        a, b, d,
        b, c, d,
        c, a, d
    };

    tetrahedron = makeShape(vertices);
}

void task1_draw() {
    glUseProgram(program);

    // Поворот и перемещение через uniform
    setTransform(program, 8.0f, -8.0f, offsetX, offsetY, offsetZ);

    drawShape(tetrahedron);
}

void task1_key(unsigned char key) {
    const float step = 0.1f;

    switch (key) {
    case 'a': offsetX -= step; break;
    case 'd': offsetX += step; break;
    case 's': offsetY -= step; break;
    case 'w': offsetY += step; break;
    case 'q': offsetZ -= step; break;
    case 'e': offsetZ += step; break;

    case 'r':
        offsetX = 0.0f;
        offsetY = 0.0f;
        offsetZ = 0.0f;
        break;
    }

    offsetX = std::clamp(offsetX, -1.4f, 1.4f);
    offsetY = std::clamp(offsetY, -1.4f, 1.4f);
    offsetZ = std::clamp(offsetZ, -2.0f, 1.2f);
}

void task1_release() {
    destroyShape(tetrahedron);
    glDeleteProgram(program);
}