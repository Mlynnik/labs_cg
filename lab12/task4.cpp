#include "common.h"
#include <cmath>
#include <algorithm>

static GLuint program;
static Shape circle;
static float scaleX = 1.0f;
static float scaleY = 1.0f;

static const char* VS = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

uniform vec2 uScale;

out vec3 vColor;

void main() {
    gl_Position = vec4(aPos.x * uScale.x, aPos.y * uScale.y, 0.0, 1.0);
    vColor = aColor;
}
)";

static const char* FS = R"(#version 330 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)";

static void hsv2rgb(float h, float& r, float& g, float& b) {
    float x = 1.0f - std::fabs(std::fmod(h * 6.0f, 2.0f) - 1.0f);
    if (h < 1.0f / 6.0f) {
        r = 1; g = x; b = 0;
    }
    else if (h < 2.0f / 6.0f) {
        r = x; g = 1; b = 0;
    }
    else if (h < 3.0f / 6.0f) {
        r = 0; g = 1; b = x;
    }
    else if (h < 4.0f / 6.0f) {
        r = 0; g = x; b = 1;
    }
    else if (h < 5.0f / 6.0f) {
        r = x; g = 0; b = 1;
    }
    else {
        r = 1; g = 0; b = x;
    }
}

static std::vector<Vertex> makeCircle() {
    const int sectors = 180;
    const float radius = 0.58f;
    std::vector<Vertex> vertices;
    vertices.push_back({ 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f });
    for (int i = 0; i <= sectors; ++i) {
        float h = float(i % sectors) / sectors;
        float angle = 2.0f * PI * h;
        float x = radius * std::cos(angle);
        float y = radius * std::sin(angle);
        float r, g, b;
        hsv2rgb(h, r, g, b);
        vertices.push_back({ x, y, 0.0f, r, g, b, 0.0f, 0.0f });
    }
    return vertices;
}

void task4_init() {
    program = compileProgram(VS, FS);
    circle = makeShape(makeCircle());
}

void task4_draw() {
    glUseProgram(program);
    glUniform2f(glGetUniformLocation(program, "uScale"), scaleX, scaleY);
    drawShape(circle, GL_TRIANGLE_FAN);
}

void task4_key(unsigned char key) {
    const float step = 0.05f;
    switch (key) {
    case 'a': scaleX -= step; break;
    case 'd': scaleX += step; break;
    case 's': scaleY -= step; break;
    case 'w': scaleY += step; break;
    case 'r':
        scaleX = 1.0f;
        scaleY = 1.0f;
        break;
    }
    scaleX = std::clamp(scaleX, 0.2f, 1.6f);
    scaleY = std::clamp(scaleY, 0.2f, 1.6f);
}

void task4_release() {
    destroyShape(circle);
    glDeleteProgram(program);
}