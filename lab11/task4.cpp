#include "common.h"
#include <cmath>

static GLuint program;
static Shape  quad, fan, pent;

static const char* VS = R"(#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec3 aColor;
out vec3 vColor;
void main() {
    vColor = aColor;                     // передаём цвет во фрагментный шейдер
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";

static const char* FS = R"(#version 330 core
in vec3 vColor;                          // интерполируется между вершинами
out vec4 FragColor;
void main() { FragColor = vec4(vColor, 1.0); }
)";

static void hsv2rgb(float h, float& r, float& g, float& b) {
    float x = 1.0f - std::fabs(std::fmod(h * 6.0f, 2.0f) - 1.0f);
    if (h < 1.f / 6) { r = 1; g = x; b = 0; }
    else if (h < 2.f / 6) { r = x; g = 1; b = 0; }
    else if (h < 3.f / 6) { r = 0; g = 1; b = x; }
    else if (h < 4.f / 6) { r = 0; g = x; b = 1; }
    else if (h < 5.f / 6) { r = x; g = 0; b = 1; }
    else { r = 1; g = 0; b = x; }
}

static std::vector<VertexC> colorizeAround(const std::vector<Vertex>& src,
    float cx, float cy) {
    std::vector<VertexC> out;
    out.reserve(src.size());
    for (const Vertex& v : src) {
        float h = std::atan2(v.y - cy, v.x - cx) / (2.0f * PI) + 0.5f;
        h -= std::floor(h);
        float r, g, b; hsv2rgb(h, r, g, b);
        out.push_back({ v.x, v.y, r, g, b });
    }
    return out;
}

void task4_init() {
    program = compileProgram(VS, FS);

    quad = makeShape(colorizeAround(
        makeQuad(-0.70f, 0.0f, 0.50f, 0.50f), -0.65f, 0.0f));
    fan = makeShape(colorizeAround(
        makeFan(-0.05f, 0.0f, 0.35f, 6), 0.00f, 0.0f));
    pent = makeShape(colorizeAround(
        makePentagon(0.65f, 0.0f, 0.35f), 0.65f, 0.0f));
}

void task4_draw() {
    glUseProgram(program);

    glBindVertexArray(quad.vao);
    glDrawArrays(GL_TRIANGLES, 0, quad.count);

    glBindVertexArray(fan.vao);
    glDrawArrays(GL_TRIANGLES, 0, fan.count);

    glBindVertexArray(pent.vao);
    glDrawArrays(GL_TRIANGLES, 0, pent.count);

    glBindVertexArray(0);
}