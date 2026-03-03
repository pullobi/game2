#pragma once
#include "types.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <memory>
#include "Camera.h"
#include <World/World.h>


struct GUIInteraction{
    int world_steps;
    int world_size;
    bool regen;
};

class Renderer {
public:
    bool init(const WindowOptions& window_options);
    void renderMesh(const Mesh& mesh);
    void present(GUIInteraction* interaction);
    void destroy();

    GLFWwindow* getWindow() const { return window; }
    void setViewProj(const glm::mat4& viewProj) { this->viewProj = viewProj; }


    void setCamera(std::shared_ptr<Camera> cam) { camera = cam; }


    std::shared_ptr<Mesh> generateMeshFromWorld(World* world);

    void renderGui(GUIInteraction*);

    Texture loadTexture(const std::string& path);
private:
    GLFWwindow* window = nullptr;
    glm::mat4 viewProj = glm::mat4(1.0f);

    GLuint shaderProgram = 0;
    GLuint vao = 0, vbo = 0, ebo = 0;

    std::shared_ptr<Camera> camera;

    GLuint loadShader(const char* path, GLenum type);
    GLuint createProgram(const char* vshPath, const char* fshPath);

    void setupVertexArray();
};

