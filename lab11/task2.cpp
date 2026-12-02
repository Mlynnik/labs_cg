#include "common.h"
#include <cstdio>

static GLuint progQuad, progFan, progPent;
static Shape  quad, fan, pent;

static const char* VS = R"(#version 330 core
layout(location = 0) in vec2 aPos;
void main() { gl_Position = vec4(aPos, 0.0, 1.0); }
)";

// Собираем фрагментный шейдер с зашитым в код цветом
static GLuint makeFlatProgram(const char* rgba) {
    char fs[512];
    snprintf(fs, sizeof(fs),
        "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main() { FragColor = vec4(%s); }\n", rgba);
    return compileProgram(VS, fs);
}

void task2_init() {
    progQuad = makeFlatProgram("0.90, 0.25, 0.25, 1.0");  
    progFan = makeFlatProgram("0.25, 0.55, 0.95, 1.0");  
    progPent = makeFlatProgram("1.00, 0.85, 0.15, 1.0");  

    quad = makeShape(makeQuad(-0.70f, 0.0f, 0.50f, 0.50f));
    fan = makeShape(makeFan(-0.05f, 0.0f, 0.35f, 6));
    pent = makeShape(makePentagon(0.65f, 0.0f, 0.35f));
}

void task2_draw() {
    glUseProgram(progQuad); glBindVertexArray(quad.vao);
    glDrawArrays(GL_TRIANGLES, 0, quad.count);

    glUseProgram(progFan);  glBindVertexArray(fan.vao);
    glDrawArrays(GL_TRIANGLES, 0, fan.count);

    glUseProgram(progPent); glBindVertexArray(pent.vao);
    glDrawArrays(GL_TRIANGLES, 0, pent.count);

    glBindVertexArray(0);
}