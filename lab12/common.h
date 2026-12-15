#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#define GLEW_STATIC
#define FREEGLUT_STATIC
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <vector>

constexpr float PI = 3.14159265358979f;

// Координаты, цвет и текстурные координаты
struct Vertex {
    float x, y, z;
    float r, g, b;
    float u, v;
};

// Объект для отрисовки
struct Shape {
    GLuint vao = 0;
    GLuint vbo = 0;
    GLsizei count = 0;
};

// Шейдеры
GLuint compileProgram(const char* vsSrc, const char* fsSrc);

extern const char* VS3D;

// Буферы
Shape makeShape(const std::vector<Vertex>& vertices);

void drawShape(const Shape& shape, GLenum mode = GL_TRIANGLES);

void destroyShape(Shape& shape);

// Геометрия
std::vector<Vertex> makeCube();

// Текстуры
GLuint loadTexture(const char* path, int kind = 0);

// Преобразования
void setTransform(GLuint program, float angleX, float angleY, float x = 0.0f, float y = 0.0f, float z = 0.0f);