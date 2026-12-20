#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <string>

constexpr float PI = 3.14159265358979f;

// Вершина модели
struct Vertex {
    float x, y, z;
    float u, v;
};

// Загруженная модель
struct Model {
    GLuint vao = 0;
    GLuint vbo = 0;
    GLsizei count = 0;
};

// Параметры планеты
struct Planet {
    float radius;
    float scale;
    float orbitSpeed;
    float rotationSpeed;
    float orbitAngle;
    float rotationAngle;
    glm::vec3 color;
};

// Параметры камеры
struct Camera {
    glm::vec3 position = glm::vec3(0.0f, 10.0f, 22.0f);
    float yaw = -90.0f;
    float pitch = -25.0f;
    float speed = 0.4f;
};

// Общие функции
GLuint compileProgram(const char* vsSrc, const char* fsSrc);
GLuint loadTexture(const char* path);

Model loadModel(const std::string& path);
void destroyModel(Model& model);

void task2_init();
void task2_draw(const glm::mat4& view, const glm::mat4& projection);
void task2_release();

extern std::vector<Planet> planets;

void task3_init();
void task3_update(float deltaTime);
glm::mat4 getPlanetMatrix(const Planet& planet);

extern Camera camera;

glm::vec3 getCameraDirection();
glm::mat4 getViewMatrix();
glm::mat4 getProjectionMatrix(int width, int height);

void task4_key(unsigned char key);
void task4_special(int key);