#include "common.h"
#include <cmath>
#include <cstdio>

std::vector<Vertex> fanTriangulate(const std::vector<Vertex>& poly) {
    std::vector<Vertex> out;
    for (size_t i = 1; i + 1 < poly.size(); ++i) {
        out.push_back(poly[0]);
        out.push_back(poly[i]);
        out.push_back(poly[i + 1]);
    }
    return out;
}

std::vector<Vertex> makeQuad(float cx, float cy, float w, float h) {
    float hw = w * 0.5f, hh = h * 0.5f;
    std::vector<Vertex> poly = {
        { cx - hw, cy - hh },{ cx + hw, cy - hh },
        { cx + hw, cy + hh },{ cx - hw, cy + hh }
    };
    return fanTriangulate(poly);       // 4 точки -> 2 треугольника -> 6 вершин
}

std::vector<Vertex> makeFan(float cx, float cy, float r, int sectors) {
    std::vector<Vertex> out;
    for (int i = 0; i < sectors; ++i) {
        float a0 = PI * i / sectors;
        float a1 = PI * (i + 1) / sectors;
        out.push_back({ cx, cy });
        out.push_back({ cx + r * std::cos(a0), cy + r * std::sin(a0) });
        out.push_back({ cx + r * std::cos(a1), cy + r * std::sin(a1) });
    }
    return out;
}

std::vector<Vertex> makePentagon(float cx, float cy, float r) {
    std::vector<Vertex> poly;
    for (int i = 0; i < 5; ++i) {
        float a = PI / 2 + 2 * PI * i / 5;
        poly.push_back({ cx + r * std::cos(a), cy + r * std::sin(a) });
    }
    return fanTriangulate(poly);       // 5 точек -> 3 треугольника -> 9 вершин
}


static GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        fprintf(stderr, "Shader error:\n%s\n", log);
    }
    return s;
}

GLuint compileProgram(const char* vsSrc, const char* fsSrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vsSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsSrc);
    GLuint p = glCreateProgram();
    glAttachShader(p, vs); glAttachShader(p, fs); glLinkProgram(p);
    GLint ok = 0; glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(p, sizeof(log), nullptr, log);
        fprintf(stderr, "Link error:\n%s\n", log);
    }
    glDeleteShader(vs); glDeleteShader(fs);
    return p;
}


Shape makeShape(const std::vector<Vertex>& v) {
    Shape s; s.count = (GLsizei)v.size();
    glGenVertexArrays(1, &s.vao);
    glGenBuffers(1, &s.vbo);
    glBindVertexArray(s.vao);
    glBindBuffer(GL_ARRAY_BUFFER, s.vbo);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vertex), v.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glBindVertexArray(0);
    return s;
}

Shape makeShape(const std::vector<VertexC>& v) {
    Shape s; s.count = (GLsizei)v.size();
    glGenVertexArrays(1, &s.vao);
    glGenBuffers(1, &s.vbo);
    glBindVertexArray(s.vao);
    glBindBuffer(GL_ARRAY_BUFFER, s.vbo);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(VertexC), v.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(VertexC), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexC), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);
    return s;
}