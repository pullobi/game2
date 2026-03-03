#include "Renderer.h"
#include <fstream>
#include <iostream>
#include <sstream>

#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "defaults.h"

#include "../World/World.h"

static std::string readFile(const char* path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << path << std::endl;
        return {};
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint Renderer::loadShader(const char* path, GLenum type) {
    std::string src = readFile(path);
    const char* csrc = src.c_str();

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &csrc, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, 1024, nullptr, log);
        std::cerr << "Shader compile error (" << path << "): " << log << std::endl;
    }
    return shader;
}

GLuint Renderer::createProgram(const char* vshPath, const char* fshPath) {
    GLuint vs = loadShader(vshPath, GL_VERTEX_SHADER);
    GLuint fs = loadShader(fshPath, GL_FRAGMENT_SHADER);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(prog, 1024, nullptr, log);
        std::cerr << "Program link error: " << log << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);

    return prog;
}

void Renderer::setupVertexArray() {
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
        (void*)offsetof(Vertex, uv)
    );

    glBindVertexArray(0);
}

bool Renderer::init(const WindowOptions& window_options) {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return false;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    window = glfwCreateWindow(
        window_options.width,
        window_options.height,
        window_options.title,
        nullptr,
        nullptr
    );

    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(window_options.vsync ? 1 : 0);

    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Failed to init GLEW: "
                  << glewGetErrorString(err) << std::endl;
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);



    shaderProgram = createProgram(SHADER_MAIN_VSH, SHADER_MAIN_FSH);

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    setupVertexArray();


    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, false);
    ImGui_ImplOpenGL3_Init("#version 330");


    glfwSetFramebufferSizeCallback(window,
        [](GLFWwindow* window, int width, int height) {
            glViewport(0, 0, width, height);
        }
    );

    return true;
}

Texture Renderer::loadTexture(const std::string& path) {
    Texture tex{};

    glGenTextures(1, &tex.id);
    glBindTexture(GL_TEXTURE_2D, tex.id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    int w, h, channels;
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(
        path.c_str(),
        &w,
        &h,
        &channels,
        4
    );

    if (!data) {
        std::cerr << "Failed to load texture: " << path << std::endl;
        return tex;
    }

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        w,
        h,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    return tex;
}

void Renderer::renderMesh(const Mesh& mesh) {
    if (!window || glfwWindowShouldClose(window))
        return;

    glUseProgram(shaderProgram);

    if (camera) {
        viewProj = camera->getViewProjection();
    }

    glm::mat4 mvp = viewProj * mesh.model;
    GLint loc = glGetUniformLocation(shaderProgram, "uMVP");
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(mvp));

    glBindVertexArray(vao);

    for (const SubMesh& part : mesh.parts) {


        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(
            GL_ARRAY_BUFFER,
            part.vertices.size() * sizeof(Vertex),
            part.vertices.data(),
            GL_STATIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            part.indices.size() * sizeof(uint32_t),
            part.indices.data(),
            GL_STATIC_DRAW
        );

        // Bind texture for this submesh (if any)
        if (part.texture) {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, part.texture->id);

            GLint texLoc = glGetUniformLocation(shaderProgram, "uTexture");
            if (texLoc != -1) {
                glUniform1i(texLoc, 0);
            }
        }

        // Draw this submesh
        glDrawElements(
            GL_TRIANGLES,
            (GLsizei)part.indices.size(),
            GL_UNSIGNED_INT,
            nullptr
        );
    }

    glBindVertexArray(0);
}

std::shared_ptr<Mesh> Renderer::generateMeshFromWorld(World* world) {
    if (!world) return nullptr;

    auto mesh = std::make_shared<Mesh>();
    mesh->model = glm::mat4(1.0f);

    SubMesh part{};
    part.vertices = world->getVertices();
    part.indices  = world->getIndices();
    part.texture  = nullptr;

    mesh->parts.push_back(std::move(part));
    return mesh;
}

void Renderer::renderGui(GUIInteraction* interaction) {
    if (!camera)
        return;

    ImGui::Begin("Camera");

    ImGui::DragFloat3("Position", &camera->position.x, 0.05f);
    ImGui::DragFloat("Pitch", &camera->pitch, 0.2f, -89.0f, 89.0f);
    ImGui::DragFloat("Yaw", &camera->yaw, 0.2f, -180.0f, 180.0f);
    ImGui::DragFloat("FOV", &camera->fov, 0.1f, 10.0f, 120.0f);

    ImGui::End();

    ImGui::Begin("World Gen");
    ImGui::DragInt("World Size", &interaction->world_size, 0.2, 1, 200);
    ImGui::DragInt("World Steps", &interaction->world_steps, 0.2, 1, 200);
    if(ImGui::Button("Regenerate World")){
        interaction->regen=true;
    }
    ImGui::End();
}

void Renderer::present(GUIInteraction* interaction) {
    if (!window)
        return;

    // Start ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    renderGui(interaction);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
    glfwPollEvents();
}

void Renderer::destroy() {
    if (shaderProgram) glDeleteProgram(shaderProgram);
    if (vbo) glDeleteBuffers(1, &vbo);
    if (ebo) glDeleteBuffers(1, &ebo);
    if (vao) glDeleteVertexArrays(1, &vao);

    // ImGui shutdown
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }

    glfwTerminate();
}