#include "common.h"
#include <cmath>

std::vector<Planet> planets;

void task3_init() {
    planets = {
        { 0.0f, 1.60f, 0.0f, 0.35f, 0.0f, 0.0f,{ 1.00f, 0.75f, 0.20f } },
        { 3.5f, 0.35f, 1.2f, 1.10f, 0.0f, 0.0f,{ 0.30f, 0.65f, 1.00f } },
        { 5.2f, 0.50f, 0.9f, 0.90f, 1.0f, 0.0f,{ 1.00f, 0.40f, 0.65f } },
        { 7.0f, 0.65f, 0.7f, 0.75f, 2.0f, 0.0f,{ 0.35f, 1.00f, 0.45f } },
        { 9.0f, 0.80f, 0.5f, 0.60f, 3.0f, 0.0f,{ 0.70f, 0.45f, 1.00f } },
        { 11.5f, 1.00f, 0.3f, 0.45f, 4.0f, 0.0f,{ 1.00f, 0.55f, 0.25f } }
    };
}

void task3_update(float deltaTime) {
    for (Planet& planet : planets) {
        planet.orbitAngle += planet.orbitSpeed * deltaTime;
        planet.rotationAngle += planet.rotationSpeed * deltaTime;
        planet.orbitAngle = std::fmod(planet.orbitAngle, 2.0f * PI);
        planet.rotationAngle = std::fmod(planet.rotationAngle, 2.0f * PI);
    }
}

glm::mat4 getPlanetMatrix(const Planet& planet) {
    float x = planet.radius * std::cos(planet.orbitAngle);
    float z = planet.radius * std::sin(planet.orbitAngle);
    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(x, 0.0f, z));
    model = glm::rotate(model, glm::radians(25.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, planet.rotationAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(planet.scale));
    return model;
}