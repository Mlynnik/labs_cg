#include "common.h"
#include <cmath>
#include <cstdio>
#include <cstddef>
#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Общий вершинный шейдер для заданий 1-3
const char* VS3D = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aUV;

uniform vec3 uOffset;
uniform vec2 uAngles;

out vec3 vColor;
out vec2 vUV;

void main() {
    float cx = cos(uAngles.x);
    float sx = sin(uAngles.x);
    float cy = cos(uAngles.y);
    float sy = sin(uAngles.y);

    // Поворот вокруг оси Y
    vec3 p = vec3(cy * aPos.x + sy * aPos.z, aPos.y, -sy * aPos.x + cy * aPos.z);

    // Поворот вокруг оси X
    p = vec3(p.x, cx * p.y - sx * p.z, sx * p.y + cx * p.z);

    // Перемещение объекта
    p += uOffset;

    // Удаление объекта от камеры
    p.z -= 3.4;

    // Перспективная проекция
    float n = 0.1;
    float f = 20.0;

    gl_Position = vec4(2.4 * p.x, 2.4 * p.y, -(f + n) / (f - n) * p.z - 2.0 * f * n / (f - n), -p.z);

    vColor = aColor;
    vUV = aUV;
}
)";

// Компиляция отдельного шейдера
static GLuint compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);

    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(log);
    }

    return shader;
}

// Создание шейдерной программы
GLuint compileProgram(const char* vsSrc, const char* fsSrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vsSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsSrc);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);

    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        glDeleteProgram(program);
        throw std::runtime_error(log);
    }

    return program;
}

// Создание VAO и VBO
Shape makeShape(const std::vector<Vertex>& vertices) {
    Shape shape;
    shape.count = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &shape.vao);
    glGenBuffers(1, &shape.vbo);

    glBindVertexArray(shape.vao);
    glBindBuffer(GL_ARRAY_BUFFER, shape.vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    // Атрибут 0: координаты XYZ
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));

    // Атрибут 1: цвет RGB
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, r));

    // Атрибут 2: текстурные координаты UV
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    return shape;
}

// Отрисовка объекта
void drawShape(const Shape& shape, GLenum mode) {
    glBindVertexArray(shape.vao);
    glDrawArrays(mode, 0, shape.count);
    glBindVertexArray(0);
}

// Освобождение буферов
void destroyShape(Shape& shape) {
    glDeleteBuffers(1, &shape.vbo);
    glDeleteVertexArrays(1, &shape.vao);
    shape = {};
}

// Построение куба
std::vector<Vertex> makeCube() {
    const float s = 0.65f;

    // Восемь углов куба
    const float points[8][3] = {
        { -s, -s, -s },
        { s, -s, -s },
        { s,  s, -s },
        { -s,  s, -s },
        { -s, -s,  s },
        { s, -s,  s },
        { s,  s,  s },
        { -s,  s,  s }
    };

    // Шесть граней куба
    const int faces[6][4] = {
        { 1, 0, 3, 2 },
        { 4, 5, 6, 7 },
        { 0, 4, 7, 3 },
        { 5, 1, 2, 6 },
        { 7, 6, 2, 3 },
        { 0, 1, 5, 4 }
    };

    // Текстурные координаты углов грани
    const float uv[4][2] = {
        { 0.0f, 0.0f },
        { 1.0f, 0.0f },
        { 1.0f, 1.0f },
        { 0.0f, 1.0f }
    };

    // Разбиение грани на два треугольника
    const int order[6] = { 0, 1, 2, 0, 2, 3 };

    std::vector<Vertex> vertices;

    for (int face = 0; face < 6; ++face) {
        for (int k = 0; k < 6; ++k) {
            int corner = order[k];
            int index = faces[face][corner];

            float x = points[index][0];
            float y = points[index][1];
            float z = points[index][2];

            // Цвет зависит от координат вершины
            float r = x > 0 ? 1.0f : 0.15f;
            float g = y > 0 ? 1.0f : 0.15f;
            float b = z > 0 ? 1.0f : 0.15f;

            vertices.push_back({ x, y, z, r, g, b, uv[corner][0], uv[corner][1] });
        }
    }

    return vertices;
}

// Загрузка текстуры
GLuint loadTexture(const char* path, int kind) {
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Параметры повторения
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Параметры фильтрации
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &width, &height, &channels, 4);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
    else {
        // Запасная текстура, если изображение отсутствует
        printf("Texture not found: %s. Using fallback.\n", path);

        const int size = 128;
        std::vector<unsigned char> pixels(size * size * 4);

        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                int i = (y * size + x) * 4;

                if (kind == 0) {
                    // Шахматная текстура
                    bool c = ((x / 16 + y / 16) % 2 == 0);

                    pixels[i] = c ? 240 : 40;
                    pixels[i + 1] = c ? 220 : 100;
                    pixels[i + 2] = 180;
                }
                else {
                    // Диагональные полосы
                    bool c = ((x + y) / 12) % 2 == 0;

                    pixels[i] = c ? 240 : 50;
                    pixels[i + 1] = c ? 100 : 180;
                    pixels[i + 2] = c ? 30 : 80;
                }

                pixels[i + 3] = 255;
            }
        }

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    }

    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);

    return texture;
}

// Передача преобразований через uniform
void setTransform(GLuint program, float angleX, float angleY, float x, float y, float z) {
    glUniform2f(glGetUniformLocation(program, "uAngles"), angleX * PI / 180.0f, angleY * PI / 180.0f);
    glUniform3f(glGetUniformLocation(program, "uOffset"), x, y, z);
}