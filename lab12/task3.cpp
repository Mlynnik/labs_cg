#include "common.h"
#include <algorithm>
#include <cstdio>

static GLuint program;
static GLuint texture1, texture2;
static Shape cube;
static float mixValue = 0.5f;

static const char* FS = R"(#version 330 core
in vec2 vUV;

uniform sampler2D uTexture1;
uniform sampler2D uTexture2;
uniform float uMix;

out vec4 FragColor;

void main() {
    vec4 color1 = texture(uTexture1, vUV);
    vec4 color2 = texture(uTexture2, vUV);

    FragColor = mix(color1, color2, uMix);
}
)";

void task3_init() {
    program = compileProgram(VS3D, FS);
    cube = makeShape(makeCube());
    texture1 = loadTexture("texture1.jpg", 0);
    texture2 = loadTexture("texture2.jpg", 1);
}

void task3_draw() {
    glUseProgram(program);
    setTransform(program, 25.0f, -35.0f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glUniform1i(glGetUniformLocation(program, "uTexture1"), 0);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture2);
    glUniform1i(glGetUniformLocation(program, "uTexture2"), 1);
    glUniform1f(glGetUniformLocation(program, "uMix"), mixValue);
    drawShape(cube);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void task3_key(unsigned char key) {
    switch (key) {
    case '+':
    case '=':
        mixValue += 0.05f;
        break;
    case '-':
        mixValue -= 0.05f;
        break;
    case 'r':
        mixValue = 0.5f;
        break;

    default:
        return;
    }
    mixValue = std::clamp(mixValue, 0.0f, 1.0f);
    printf("Texture 1: %.0f%% | Texture 2: %.0f%%\n", (1.0f - mixValue) * 100, mixValue * 100);
}

void task3_release() {
    destroyShape(cube);
    glDeleteTextures(1, &texture1);
    glDeleteTextures(1, &texture2);
    glDeleteProgram(program);
}