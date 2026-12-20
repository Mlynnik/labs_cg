#include "common.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <cmath>

Camera camera;

glm::vec3 getCameraDirection() {
    float yaw = glm::radians(camera.yaw);
    float pitch = glm::radians(camera.pitch);
    glm::vec3 direction;
    direction.x = std::cos(yaw) * std::cos(pitch);
    direction.y = std::sin(pitch);
    direction.z = std::sin(yaw) * std::cos(pitch);
    return glm::normalize(direction);
}

glm::mat4 getViewMatrix() {
    glm::vec3 direction = getCameraDirection();
    glm::vec3 target = camera.position + direction;
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    return glm::lookAt(camera.position, target, up);
}

glm::mat4 getProjectionMatrix(int width, int height) {
    float aspect = static_cast<float>(std::max(width, 1)) / std::max(height, 1);
    return glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
}

void task4_key(unsigned char key) {
    glm::vec3 direction = getCameraDirection();
    glm::vec3 up(0.0f, 1.0f, 0.0f);
    glm::vec3 right = glm::normalize(glm::cross(direction, up));
    switch (key) {
    case 'w': camera.position += direction * camera.speed; break;
    case 's': camera.position -= direction * camera.speed; break;
    case 'a': camera.position -= right * camera.speed; break;
    case 'd': camera.position += right * camera.speed; break;
    case 'q': camera.position += up * camera.speed; break;
    case 'e': camera.position -= up * camera.speed; break;
    case 'r':
        camera = Camera{};
        break;
    }
}

void task4_special(int key) {
    const float step = 3.0f;
    switch (key) {
    case GLUT_KEY_LEFT:
        camera.yaw -= step;
        break;
    case GLUT_KEY_RIGHT: 
        camera.yaw += step; 
        break;
    case GLUT_KEY_UP: 
        camera.pitch += step;
        break;
    case GLUT_KEY_DOWN: 
        camera.pitch -= step; 
        break;
    }
    camera.pitch = std::clamp(camera.pitch, -89.0f, 89.0f);
}