#include "common.h"

static GLuint program;
static GLuint texture;
static Model model;

constexpr int INSTANCE_COUNT = 6;

// Вершинный шейдер
static const char* VS = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aUV;
uniform mat4 uModels[6];
uniform vec3 uColors[6];
uniform mat4 uView;
uniform mat4 uProjection;
out vec2 vUV;
out vec3 vColor;

void main() {
    mat4 modelMatrix = uModels[gl_InstanceID];
    gl_Position = uProjection * uView * modelMatrix * vec4(aPos, 1.0);
    vUV = aUV;
    vColor = uColors[gl_InstanceID];
}
)";

static const char* FS = R"(#version 330 core
in vec2 vUV;
in vec3 vColor;
uniform sampler2D uTexture;
out vec4 FragColor;

void main() {
    vec4 texColor = texture(uTexture, vUV);
    FragColor = texColor * vec4(vColor, 1.0);
}
)";

void task2_init() {
    program = compileProgram(VS, FS);
    model = loadModel("model.obj");
    texture = loadTexture("texture.jpg");
}

void task2_draw(const glm::mat4& view, const glm::mat4& projection) {
    glUseProgram(program);
    glm::mat4 modelMatrices[INSTANCE_COUNT];
    glm::vec3 colors[INSTANCE_COUNT];
    for (int i = 0; i < INSTANCE_COUNT; ++i) {
        modelMatrices[i] = getPlanetMatrix(planets[i]);
        colors[i] = planets[i].color;
    }
    glUniformMatrix4fv(glGetUniformLocation(program, "uModels[0]"), INSTANCE_COUNT, GL_FALSE, glm::value_ptr(modelMatrices[0]));
    glUniform3fv(glGetUniformLocation(program, "uColors[0]"), INSTANCE_COUNT, glm::value_ptr(colors[0]));
    glUniformMatrix4fv(glGetUniformLocation(program, "uView"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(program, "uProjection"), 1, GL_FALSE, glm::value_ptr(projection));
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glUniform1i(glGetUniformLocation(program, "uTexture"), 0);
    glBindVertexArray(model.vao);
    glDrawArraysInstanced(GL_TRIANGLES, 0, model.count, INSTANCE_COUNT);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void task2_release() {
    destroyModel(model);
    glDeleteTextures(1, &texture);
    glDeleteProgram(program);
}
