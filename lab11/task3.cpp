#include "common.h"

static GLuint program;
static Shape  quad, fan, pent;

static const char* VS = R"(#version 330 core
layout(location = 0) in vec2 aPos;
void main() { gl_Position = vec4(aPos, 0.0, 1.0); }
)";

static const char* FS = R"(#version 330 core
uniform vec4 uColor;          // цвет приходит из основной программы
out vec4 FragColor;
void main() { FragColor = uColor; }
)";

void task3_init() {
    program = compileProgram(VS, FS);
    quad = makeShape(makeQuad(-0.70f, 0.0f, 0.50f, 0.50f));
    fan = makeShape(makeFan(-0.05f, 0.0f, 0.35f, 6));
    pent = makeShape(makePentagon(0.65f, 0.0f, 0.35f));
}

void task3_draw() {
    glUseProgram(program);
    GLint loc = glGetUniformLocation(program, "uColor");

    glBindVertexArray(quad.vao);
    glUniform4f(loc, 0.90f, 0.25f, 0.25f, 1.0f);
    glDrawArrays(GL_TRIANGLES, 0, quad.count);

    glBindVertexArray(fan.vao);
    glUniform4f(loc, 0.25f, 0.55f, 0.95f, 1.0f);
    glDrawArrays(GL_TRIANGLES, 0, fan.count);

    glBindVertexArray(pent.vao);
    glUniform4f(loc, 1.00f, 0.85f, 0.15f, 1.0f);
    glDrawArrays(GL_TRIANGLES, 0, pent.count);

    glBindVertexArray(0);
}