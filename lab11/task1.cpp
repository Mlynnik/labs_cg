#include "common.h"

static GLuint program;
static Shape  quad, fan, pent;

static const char* VS = R"(#version 330 core
layout(location = 0) in vec2 aPos;
void main() { gl_Position = vec4(aPos, 0.0, 1.0); }
)";

static const char* FS = R"(#version 330 core
out vec4 FragColor;
void main() { FragColor = vec4(0.85, 0.85, 0.9, 1.0); }
)";

void task1_init() {
    program = compileProgram(VS, FS);
    quad = makeShape(makeQuad(-0.70f, 0.0f, 0.50f, 0.50f));
    fan = makeShape(makeFan(-0.05f, 0.0f, 0.35f, 6));
    pent = makeShape(makePentagon(0.65f, 0.0f, 0.35f));
}

void task1_draw() {
    glUseProgram(program);

    // четырёхугольник: 6 вершин
    glBindVertexArray(quad.vao);
    glDrawArrays(GL_TRIANGLES, 0, quad.count);

    // веер: 6 треугольников = 18 вершин
    glBindVertexArray(fan.vao);
    glDrawArrays(GL_TRIANGLES, 0, fan.count);

    // пятиугольник: 9 вершин
    glBindVertexArray(pent.vao);
    glDrawArrays(GL_TRIANGLES, 0, pent.count);

    glBindVertexArray(0);
}