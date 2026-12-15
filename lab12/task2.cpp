#include "common.h"
#include <algorithm>
#include <cstdio>

static GLuint program;
static GLuint texture;
static Shape cube;
static float mixValue = 0.45f;

static const char* FS = R"(#version 330 core
in vec3 vColor;
in vec2 vUV;

uniform sampler2D uTexture;
uniform float uMix;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(uTexture, vUV);
    FragColor = mix(texColor, vec4(vColor, 1.0), uMix);
}
)";

void task2_init() {
    program = compileProgram(VS3D, FS);
    cube = makeShape(makeCube());
    texture = loadTexture("texture1.jpg", 0);
}

void task2_draw() {
    glUseProgram(program);
    setTransform(program, 25.0f, -35.0f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glUniform1i(glGetUniformLocation(program, "uTexture"), 0);
    glUniform1f(glGetUniformLocation(program, "uMix"), mixValue);
    drawShape(cube);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void task2_key(unsigned char key) {
    switch (key) {
    case '+':
    case '=':
        mixValue += 0.05f;
        break;
    case '-':
        mixValue -= 0.05f;
        break;
    case 'r':
        mixValue = 0.45f;
        break;

    default:
        return;
    }
    mixValue = std::clamp(mixValue, 0.0f, 1.0f);
    printf("Color influence: %.0f%%\n", mixValue * 100);
}

void task2_release() {
    destroyShape(cube);
    glDeleteTextures(1, &texture);
    glDeleteProgram(program);
}