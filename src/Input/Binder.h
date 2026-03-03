#pragma once
#include "InputManager.h"
#include "../Renderer/Camera.h"
#include <memory>
#include "imgui.h"
#include <GLFW/glfw3.h>



class Binder {
public:
    bool cursorLocked = false;
    bool cursorToggleRequested = false;

    Binder(InputManager* inputManager, GLFWwindow* window, std::shared_ptr<Camera> camera)
        : inputManager(inputManager), window(window), camera(camera) {
        const float moveSpeed = 0.1f;

        inputManager->BindKey(GLFW_KEY_EQUAL, [this](int key, int action) {
            if (action == GLFW_PRESS) {
                cursorLocked = !cursorLocked;
                cursorToggleRequested = true;
            }
        });

        inputManager->BindMouseMove([this](double xpos, double ypos) {
            if (!cursorLocked || !this->camera) return;

            ImGuiIO& io = ImGui::GetIO();
            if (io.WantCaptureMouse) return;

            static bool first = true;
            static double lastX = 0.0;
            static double lastY = 0.0;

            if (first) {
                lastX = xpos;
                lastY = ypos;
                first = false;
                return;
            }

            float xoffset = float(xpos - lastX);
            float yoffset = float(lastY - ypos);

            lastX = xpos;
            lastY = ypos;

            this->camera->yaw   += xoffset * this->camera->mouseSensitivity;
            this->camera->pitch += yoffset * this->camera->mouseSensitivity;

            if (this->camera->pitch > 89.0f)  this->camera->pitch = 89.0f;
            if (this->camera->pitch < -89.0f) this->camera->pitch = -89.0f;

            this->camera->updateCameraVectors();
        });
    }

    void tick(float deltaTime){
        if (!inputManager || !camera) return;
        ImGuiIO& io = ImGui::GetIO();

        if (cursorToggleRequested) {
            cursorToggleRequested = false;

            glfwSetInputMode(
                window,
                GLFW_CURSOR,
                cursorLocked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL
            );
            
        }

        if (io.WantCaptureKeyboard)
            return;

        const float moveSpeed = 4.5f * deltaTime;

        if (inputManager->isKeyDown(GLFW_KEY_W))
            camera->position += camera->front * moveSpeed;
        if (inputManager->isKeyDown(GLFW_KEY_S))
            camera->position -= camera->front * moveSpeed;
        if (inputManager->isKeyDown(GLFW_KEY_A))
            camera->position -= camera->right * moveSpeed;
        if (inputManager->isKeyDown(GLFW_KEY_D))
            camera->position += camera->right * moveSpeed;
        if (inputManager->isKeyDown(GLFW_KEY_SPACE))
            camera->position += camera->worldUp * moveSpeed;
        if (inputManager->isKeyDown(GLFW_KEY_LEFT_SHIFT)) 
            camera->position -= camera->worldUp * moveSpeed;
        camera->updateCameraVectors();
    };
private:
    InputManager* inputManager;
    GLFWwindow* window;
    std::shared_ptr<Camera> camera;
};