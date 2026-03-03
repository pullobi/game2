#include "InputManager.h"
#include "imgui_impl_glfw.h"


InputManager* InputManager::instance = nullptr;

InputManager::InputManager(GLFWwindow* window) : window(window) {
    instance = this; 
    glfwSetKeyCallback(window, InputManager::KeyCallback);
    glfwSetCursorPosCallback(window, InputManager::CursorPosCallback);
    glfwSetMouseButtonCallback(window, InputManager::MouseButtonCallback);
}

void InputManager::BindKey(int key, std::function<void(int, int)> callback) {
    keyCallbacks[key] = callback;
}

void InputManager::BindMouseMove(std::function<void(double, double)> callback) {
    mouseMoveCallbacks.push_back(callback);
}

void InputManager::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (instance) {
        instance->HandleKey(key, action);
    }
}

void InputManager::CursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    if (instance) {
        instance->HandleMouseMove(xpos, ypos);
    }
}

void InputManager::MouseButtonCallback(GLFWwindow* w, int button, int action, int mods) {
    ImGui_ImplGlfw_MouseButtonCallback(w, button, action, mods);

}

void InputManager::HandleKey(int key, int action) {
    if (action == GLFW_PRESS) {
        keyStates[key] = true;
    } else if (action == GLFW_RELEASE) {
        keyStates[key] = false;
    }

    auto it = keyCallbacks.find(key);
    if (it != keyCallbacks.end()) {
        it->second(key, action);
    }
}

void InputManager::HandleMouseMove(double xpos, double ypos) {
    for (auto& cb : mouseMoveCallbacks) {
        cb(xpos, ypos);
    }
}

bool InputManager::isKeyDown(int key) const {
    auto it = keyStates.find(key);
    return it != keyStates.end() && it->second;
}