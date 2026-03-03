#pragma once
#ifndef _glfw3_h_
#include <GLFW/glfw3.h>
#endif
#include <functional>
#include <unordered_map>
#include <vector>

class InputManager {
public:
    explicit InputManager(GLFWwindow* window);

    void BindKey(int key, std::function<void(int key, int action)> callback);

    bool isKeyDown(int key) const;

    void BindMouseMove(std::function<void(double, double)> callback);

    GLFWwindow* window;
    
private:
    std::unordered_map<int, std::function<void(int, int)>> keyCallbacks;
    std::unordered_map<int, bool> keyStates;

    std::vector<std::function<void(double, double)>> mouseMoveCallbacks;

    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void CursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void MouseButtonCallback(GLFWwindow* w, int button, int action, int mods);
    void HandleKey(int key, int action);
    void HandleMouseMove(double xpos, double ypos);

    static InputManager* instance;
};