#include "common.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

Light lights[3] = {
    { { -2.8f, 3.4f, 2.8f },{ 0, -1, 0 }, 1.25f, 0, true },
    { { 0, 0, 0 },{ 0.35f, -1, -0.45f }, 0.40f, 0, true },
    { { 2.7f, 3.6f, 3.0f },{ -0.15f, -1, -0.75f }, 1.10f, 28.0f, true }
};

int selected = 0;

static void showLight()
{
    const char* names[] = { "Point", "Directional", "Spot" };

    const Light& l = lights[selected];

    char title[256];

    std::snprintf(title, sizeof(title), "Lab 14 | %s %s | I=%.2f | P=(%.1f, %.1f, %.1f) | D=(%.1f, %.1f, %.1f) | Cone=%.0f", names[selected], l.enabled ? "ON" : "OFF", l.intensity, l.position.x, l.position.y, l.position.z, l.direction.x, l.direction.y, l.direction.z, 2 * l.cutoff);

    glutSetWindowTitle(title);
}

void uploadLights(GLuint program)
{
    for (int i = 0; i < 3; ++i)
    {
        std::string prefix = "uLights[" + std::to_string(i) + "].";

        const Light& l = lights[i];

        glUniform3fv(glGetUniformLocation(program, (prefix + "position").c_str()), 1, glm::value_ptr(l.position));
        glUniform3fv(glGetUniformLocation(program, (prefix + "direction").c_str()), 1, glm::value_ptr(l.direction));
        glUniform1f(glGetUniformLocation(program, (prefix + "intensity").c_str()), l.enabled ? l.intensity : 0.0f);
        glUniform1f(glGetUniformLocation(program, (prefix + "cutoff").c_str()), glm::cos(glm::radians(l.cutoff)));
    }
}

void lightKey(unsigned char key)
{
    if (key >= '1' && key <= '3')
        selected = key - '1';

    Light& l = lights[selected];

    if (key == '+' || key == '=')
        l.intensity = std::min(5.0f, l.intensity + 0.15f);

    if (key == '-' || key == '_')
        l.intensity = std::max(0.0f, l.intensity - 0.15f);

    if (key == 'f')
        l.enabled = !l.enabled;

    if (selected != 1)
    {
        if (key == 'a') l.position.x -= 0.25f;
        if (key == 'd') l.position.x += 0.25f;

        if (key == 'q') l.position.y -= 0.25f;
        if (key == 'e') l.position.y += 0.25f;

        if (key == 'w') l.position.z -= 0.25f;
        if (key == 's') l.position.z += 0.25f;
    }

    if (selected == 2)
    {
        if (key == 'z')
            l.cutoff = std::max(5.0f, l.cutoff - 2.0f);

        if (key == 'x')
            l.cutoff = std::min(75.0f, l.cutoff + 2.0f);
    }

    showLight();
}

void lightSpecial(int key)
{
    if (selected == 0) return;

    Light& l = lights[selected];

    float yaw = 0, pitch = 0;

    if (key == GLUT_KEY_LEFT) yaw = 5;
    if (key == GLUT_KEY_RIGHT) yaw = -5;

    if (key == GLUT_KEY_UP) pitch = 5;
    if (key == GLUT_KEY_DOWN) pitch = -5;

    glm::vec3 direction = glm::normalize(l.direction);

    float azimuth = std::atan2(direction.z, direction.x) + glm::radians(yaw);

    float elevation = std::clamp(std::asin(std::clamp(direction.y, -1.0f, 1.0f)) + glm::radians(pitch), glm::radians(-89.0f), glm::radians(89.0f));

    l.direction = { glm::cos(elevation) * glm::cos(azimuth), glm::sin(elevation), glm::cos(elevation) * glm::sin(azimuth) };

    showLight();
}