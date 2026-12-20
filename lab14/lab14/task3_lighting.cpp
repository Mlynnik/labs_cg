#include "common.h"
#include <stdexcept>

static GLuint program = 0;

const glm::vec3 camera(1.1f, 4.5f, 12.2f);

static const char* VS = R"(#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec3 aNormal;

uniform mat4 uModel, uViewProjection;
uniform mat3 uNormalMatrix;

out vec3 vPosition, vNormal;
out vec2 vUV;

void main()
{
    vec4 world = uModel * vec4(aPos, 1.0);

    vPosition = world.xyz;
    vNormal = uNormalMatrix * aNormal;
    vUV = aUV;

    gl_Position = uViewProjection * world;
}
)";

static const char* FS = R"(#version 330 core

struct Light
{
    vec3 position, direction;
    float intensity, cutoff;
};

uniform Light uLights[3];
uniform sampler2D uTexture;
uniform vec3 uCamera;
uniform int uMode;

in vec3 vPosition, vNormal;
in vec2 vUV;

out vec4 FragColor;

vec3 phong(vec3 base, vec3 N, vec3 L, vec3 V)
{
    float diffuse = max(dot(N, L), 0.0);

    float specular = diffuse > 0.0 ? pow(max(dot(reflect(-L, N), V), 0.0), 40.0) : 0.0;

    return base * diffuse + vec3(0.35 * specular);
}

vec3 shade(vec3 base, vec3 N, vec3 L, vec3 V)
{
    float nl = max(dot(N, L), 0.0);
    float nv = clamp(dot(N, V), 0.0, 1.0);

    if (uMode == 0)
        return phong(base, N, L, V);

    if (uMode == 1)
    {
        float diff = 0.2 + nl;

        return base * (nl <= 0.0 ? 0.0 : diff < 0.4 ? 0.3 : diff < 0.7 ? 1.0 : 1.3);
    }

    if (uMode == 2)
    {
        float k = 0.8;

        return base * pow(nl, 1.0 + k) * pow(1.0 - nv, 1.0 - k);
    }

    if (uMode == 3)
    {
        vec3 cool = min(vec3(0.0, 0.0, 0.40) + 0.25 * base, vec3(1.0));
        vec3 warm = min(vec3(0.40, 0.40, 0.0) + 0.5 * base, vec3(1.0));

        float t = clamp(0.5 * (1.0 + dot(N, L)), 0.0, 1.0);

        float spec = nl > 0.0 ? pow(max(dot(reflect(-L, N), V), 0.0), 32.0) : 0.0;

        return mix(cool, warm, t) + vec3(0.3 * spec);
    }

    float rim = pow(1.0 - nv, 3.0);

    return phong(base, N, L, V) + rim * vec3(0.18, 0.40, 0.65);
}

void main()
{
    vec3 base = texture(uTexture, vUV).rgb;

    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCamera - vPosition);

    vec3 color = vec3(0.0);

    for (int i = 0; i < 3; ++i)
    {
        if (uLights[i].intensity <= 0.0) continue;

        vec3 L;
        float attenuation = 1.0;

        if (i == 1)
        {
            L = normalize(-uLights[i].direction);
        }
        else
        {
            vec3 delta = uLights[i].position - vPosition;

            float d = length(delta);

            L = delta / max(d, 0.0001);

            attenuation = 1.0 / (1.0 + 0.09 * d + 0.032 * d * d);

            if (i == 2)
            {
                float spot = dot(normalize(uLights[i].direction), -L);

                attenuation *= spot > uLights[i].cutoff ? pow(max(spot, 0.0), 4.0) : 0.0;
            }
        }

        color += uLights[i].intensity * attenuation * (0.08 * base + shade(base, N, L, V));
    }

    FragColor = vec4(clamp(color, 0.0, 1.0), 1.0);
}
)";

static GLuint compileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char log[4096];

        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);

        throw std::runtime_error(log);
    }

    return shader;
}

void initLighting()
{
    GLuint vs = compileShader(GL_VERTEX_SHADER, VS);
    GLuint fs;

    try
    {
        fs = compileShader(GL_FRAGMENT_SHADER, FS);
    }
    catch (...)
    {
        glDeleteShader(vs);
        throw;
    }

    program = glCreateProgram();

    glAttachShader(program, vs);
    glAttachShader(program, fs);

    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint success;

    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char log[4096];

        glGetProgramInfoLog(program, sizeof(log), nullptr, log);

        throw std::runtime_error(log);
    }
}

void drawScene(int width, int height)
{
    glm::mat4 view = glm::lookAt(camera, glm::vec3(0, 0.65f, 0), glm::vec3(0, 1, 0));

    glm::mat4 projection = glm::perspective(glm::radians(36.0f), static_cast<float>(width) / height, 0.1f, 100.0f);

    glm::mat4 vp = projection * view;

    glUseProgram(program);

    glUniformMatrix4fv(glGetUniformLocation(program, "uViewProjection"), 1, GL_FALSE, glm::value_ptr(vp));
    glUniform3fv(glGetUniformLocation(program, "uCamera"), 1, glm::value_ptr(camera));
    glUniform1i(glGetUniformLocation(program, "uTexture"), 0);

    uploadLights(program);

    glActiveTexture(GL_TEXTURE0);

    for (const Object& obj : objects)
    {
        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(obj.model)));

        glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE, glm::value_ptr(obj.model));
        glUniformMatrix3fv(glGetUniformLocation(program, "uNormalMatrix"), 1, GL_FALSE, glm::value_ptr(normalMatrix));
        glUniform1i(glGetUniformLocation(program, "uMode"), obj.mode);

        glBindTexture(GL_TEXTURE_2D, obj.texture);
        glBindVertexArray(obj.vao);

        glDrawArrays(GL_TRIANGLES, 0, obj.count);
    }

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

void freeLighting()
{
    glDeleteProgram(program);
}