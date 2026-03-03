#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 position = {-4.0f, 6.0f, -4.0f};
    float pitch = -40.0f;
    float yaw = 48.0f;

    float fov = 70.0f;
    float aspect = 16.0f / 9.0f;

    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    // Camera vectors
    glm::vec3 front   = {0.0f, 0.0f, -1.0f};
    glm::vec3 up      = {0.0f, 1.0f,  0.0f};
    glm::vec3 right   = {1.0f, 0.0f,  0.0f};
    glm::vec3 worldUp = {0.0f, 1.0f,  0.0f};

    float mouseSensitivity = 0.1f;

    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, position + front, up);
    }

    void updateCameraVectors() {
        glm::vec3 f;
        f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        f.y = sin(glm::radians(pitch));
        f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        front = glm::normalize(f);

        right = glm::normalize(glm::cross(front, worldUp));
        up    = glm::normalize(glm::cross(right, front));
    }

    glm::mat4 getProjectionMatrix() const {
        return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
    }

    glm::mat4 getViewProjection() const {
        return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane) * getViewMatrix();
    }
};