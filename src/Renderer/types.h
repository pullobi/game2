#pragma once

#include <glm/glm.hpp>
#include <vector>


struct WindowOptions {
    int width = 1280;
    int height = 720;
    const char* title = "Game";
    bool vsync = true;
};

struct Shader {
    unsigned int id = 0;
    unsigned int type;
};

struct Texture {
    unsigned int id = 0;
};

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};


struct SubMesh {
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    Texture* texture = nullptr;
};

struct Mesh {
    std::vector<SubMesh> parts;
    glm::mat4 model = glm::mat4(1.0f);
};
