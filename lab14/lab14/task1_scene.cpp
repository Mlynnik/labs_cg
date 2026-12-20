#include "common.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstddef>

struct Vertex
{
    glm::vec3 position;
    glm::vec2 uv;
    glm::vec3 normal;
};

Object objects[5];

static size_t indexOf(int i, size_t count)
{
    int k = i > 0 ? i - 1 : static_cast<int>(count) + i;

    if (i == 0 || k < 0 || k >= static_cast<int>(count))
        throw std::runtime_error("Invalid OBJ index");

    return static_cast<size_t>(k);
}

static void loadObj(Object& obj, const std::string& path)
{
    std::ifstream file(path);

    if (!file) throw std::runtime_error("Cannot open " + path);

    std::vector<glm::vec3> positions, normals;
    std::vector<glm::vec2> texcoords;
    std::vector<Vertex> vertices;

    std::string line, tag;

    while (std::getline(file, line))
    {
        std::istringstream input(line);

        if (!(input >> tag)) continue;

        if (tag == "v" || tag == "vn")
        {
            glm::vec3 v;

            if (!(input >> v.x >> v.y >> v.z))
                throw std::runtime_error("Invalid OBJ vector");

            (tag == "v" ? positions : normals).push_back(v);
        }
        else if (tag == "vt")
        {
            glm::vec2 uv;

            if (!(input >> uv.x >> uv.y))
                throw std::runtime_error("Invalid OBJ texcoord");

            texcoords.push_back(uv);
        }
        else if (tag == "f")
        {
            std::vector<Vertex> face;
            std::string token;

            while (input >> token && token[0] != '#')
            {
                int p, t, n;
                char a, b;

                std::istringstream item(token);

                if (!(item >> p >> a >> t >> b >> n) || a != '/' || b != '/')
                    throw std::runtime_error("Expected v/vt/vn in " + path);

                face.push_back({ positions.at(indexOf(p, positions.size())), texcoords.at(indexOf(t, texcoords.size())), normals.at(indexOf(n, normals.size())) });
            }

            for (size_t i = 1; i + 1 < face.size(); ++i)
                vertices.insert(vertices.end(), { face[0], face[i], face[i + 1] });
        }
    }

    if (vertices.empty())
        throw std::runtime_error("Empty OBJ: " + path);

    obj.count = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &obj.vao);
    glGenBuffers(1, &obj.vbo);

    glBindVertexArray(obj.vao);
    glBindBuffer(GL_ARRAY_BUFFER, obj.vbo);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, position)));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, uv)));
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));

    for (GLuint i = 0; i < 3; ++i)
        glEnableVertexAttribArray(i);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

static GLuint loadTexture(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);

    std::string magic;
    int width, height, maxValue;

    if (!(file >> magic >> width >> height >> maxValue) || magic != "P6" || width <= 0 || height <= 0 || maxValue != 255)
        throw std::runtime_error("Invalid texture: " + path);

    file.get();

    std::vector<unsigned char> data(static_cast<size_t>(width) * height * 3);

    if (!file.read(reinterpret_cast<char*>(data.data()), data.size()))
        throw std::runtime_error("Incomplete texture: " + path);

    GLuint texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data.data());

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);

    return texture;
}

void initScene()
{
    const char* names[] = { "platform", "torus", "vase", "cone", "sphere" };

    glm::vec3 positions[] = {
        { 0, -0.2f, 0 },
        { -0.9f, 0.82f, 0 },
        { 2.7f, 0, -0.15f },
        { 0.95f, 0, 0.1f },
        { -2.7f, 0.73f, 0.1f }
    };

    glm::vec3 scales[] = {
        { 8.3f, 0.4f, 3.8f },
        { 1, 1, 1 },
        { 1, 1, 1 },
        { 1, 1, 1 },
        { 1, 1, 1 }
    };

    for (int i = 0; i < 5; ++i)
    {
        Object& obj = objects[i];

        std::string path = std::string("assets/") + names[i];

        loadObj(obj, path + ".obj");

        obj.texture = loadTexture(path + ".ppm");
        obj.mode = i;

        obj.model = glm::translate(glm::mat4(1), positions[i]);

        if (i == 1)
            obj.model = glm::rotate(obj.model, glm::radians(-18.0f), glm::vec3(0, 1, 0));

        obj.model = glm::scale(obj.model, scales[i]);
    }
}

void freeScene()
{
    for (Object& obj : objects)
    {
        glDeleteTextures(1, &obj.texture);
        glDeleteBuffers(1, &obj.vbo);
        glDeleteVertexArrays(1, &obj.vao);
    }
}