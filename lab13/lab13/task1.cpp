#include "common.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstddef>
#include <cstdio>

static int getIndex(int index, int size) {
    if (index > 0) {
        return index - 1;
    }

    if (index < 0) {
        return size + index;
    }

    throw std::runtime_error("Invalid OBJ index");
}

static Vertex parseVertex(const std::string& token, const std::vector<glm::vec3>& positions, const std::vector<glm::vec2>& texCoords) {
    size_t first = token.find('/');
    size_t second = token.find('/', first == std::string::npos ? 0 : first + 1);

    int positionIndex = std::stoi(token.substr(0, first));
    positionIndex = getIndex(positionIndex, static_cast<int>(positions.size()));

    glm::vec3 position = positions.at(positionIndex);
    glm::vec2 uv(0.0f);

    if (first != std::string::npos) {
        std::string uvString = token.substr(first + 1, second == std::string::npos ? std::string::npos : second - first - 1);

        if (!uvString.empty()) {
            int uvIndex = std::stoi(uvString);
            uvIndex = getIndex(uvIndex, static_cast<int>(texCoords.size()));

            uv = texCoords.at(uvIndex);
        }
    }

    return { position.x, position.y, position.z, uv.x, uv.y };
}

Model loadModel(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open OBJ file: " + path);
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texCoords;
    std::vector<Vertex> vertices;

    std::string line;

    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string type;

        stream >> type;

        // Координаты вершины
        if (type == "v") {
            glm::vec3 position;

            stream >> position.x >> position.y >> position.z;
            positions.push_back(position);
        }

        // Текстурные координаты
        else if (type == "vt") {
            glm::vec2 uv;

            stream >> uv.x >> uv.y;
            texCoords.push_back(uv);
        }

        // Грани модели
        else if (type == "f") {
            std::vector<Vertex> face;
            std::string token;

            while (stream >> token) {
                if (token[0] == '#') {
                    break;
                }

                face.push_back(parseVertex(token, positions, texCoords));
            }

            // Разбиение многоугольника на треугольники
            for (size_t i = 1; i + 1 < face.size(); ++i) {
                vertices.push_back(face[0]);
                vertices.push_back(face[i]);
                vertices.push_back(face[i + 1]);
            }
        }
    }

    if (vertices.empty()) {
        throw std::runtime_error("OBJ model is empty");
    }

    // Создание модели
    Model model;
    model.count = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &model.vao);
    glGenBuffers(1, &model.vbo);

    glBindVertexArray(model.vao);
    glBindBuffer(GL_ARRAY_BUFFER, model.vbo);

    // Однократная загрузка вершин в видеопамять
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    // Пространственные координаты
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, x));

    // Текстурные координаты
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, u));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    printf("Model loaded: %s\n", path.c_str());
    printf("Vertices: %d\n", model.count);
    printf("Triangles: %d\n", model.count / 3);

    return model;
}

void destroyModel(Model& model) {
    glDeleteBuffers(1, &model.vbo);
    glDeleteVertexArrays(1, &model.vao);

    model = {};
}