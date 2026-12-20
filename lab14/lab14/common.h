#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <GL/glew.h>
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

struct Object
{
    GLuint vao = 0, vbo = 0, texture = 0;
    GLsizei count = 0;
    glm::mat4 model{ 1.0f };
    int mode = 0;
};

struct Light
{
    glm::vec3 position, direction;
    float intensity, cutoff;
    bool enabled;
};

extern Object objects[5];
extern Light lights[3];
extern int selected;
extern const glm::vec3 camera;

void initScene();
void freeScene();

void initLighting();
void drawScene(int width, int height);
void freeLighting();

void uploadLights(GLuint program);
void lightKey(unsigned char key);
void lightSpecial(int key);