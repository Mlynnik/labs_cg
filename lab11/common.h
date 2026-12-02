#pragma once
#define GLEW_STATIC
#include <GL/glew.h>
#include <vector>

#define PI 3.14159265358979f

struct Vertex { float x, y; };
struct VertexC { float x, y, r, g, b; };   // позиция + цвет вершины

std::vector<Vertex> fanTriangulate(const std::vector<Vertex>& poly);
std::vector<Vertex> makeQuad(float cx, float cy, float w, float h);  // 6 вершин
std::vector<Vertex> makeFan(float cx, float cy, float r, int sectors);// 3*sectors
std::vector<Vertex> makePentagon(float cx, float cy, float r);       // 9 вершин


GLuint compileProgram(const char* vsSrc, const char* fsSrc);


struct Shape { GLuint vao = 0, vbo = 0; GLsizei count = 0; };
Shape makeShape(const std::vector<Vertex>& v);  // attrib 0: vec2 pos
Shape makeShape(const std::vector<VertexC>& v);  // attrib 0: pos, attrib 1: color