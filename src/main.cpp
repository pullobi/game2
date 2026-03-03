#include "Renderer/Renderer.h"
#include "Input/Binder.h"       // always include after renderer!
#include "Input/InputManager.h" // always include after renderer!
#include "Renderer/Camera.h"
#include "World/World.h"
#include <cstring>
#include <iostream>
#include <memory>
#include <ostream>
#define STEPS 120
#define SIZE 64

int main(int argc, const char* argv[]) {
    int steps,size = 0;
    steps = STEPS;
    size = SIZE;
    int logval=0;

    WindowOptions windowOptions;
    windowOptions.width = 1280;
    windowOptions.height = 720;
    windowOptions.title = "OpenGL";
    windowOptions.vsync = true;

    Renderer renderer;
    if (!renderer.init(windowOptions)) {
        return -1;
    }
    glViewport(0, 0, windowOptions.width, windowOptions.height);
    glEnable(GL_DEPTH_TEST);

    


    auto camera = std::make_shared<Camera>();
    camera->aspect = (float)windowOptions.width / (float)windowOptions.height;
    renderer.setCamera(camera);
    camera->updateCameraVectors();

    InputManager inputManager(renderer.getWindow());
    Binder binder(&inputManager, renderer.getWindow(), camera);



    Texture defaultTex = renderer.loadTexture("resources/default.png");


    std::shared_ptr<World> world = std::make_shared<World>(0, steps);

    world->generate({
        .begin=glm::vec2(-size/2,-size/2),
        .end=glm::vec2(size/2,size/2)
    });

    std::shared_ptr<Mesh> world_mesh = renderer.generateMeshFromWorld(world.get());
    world_mesh->parts[0].texture=&defaultTex;

    
    GUIInteraction interaction{
        .world_steps=STEPS,
        .world_size=SIZE,
        .regen=false,
    };

    float lastTime = (float)glfwGetTime();
    float deltaTime = 0.0f;
    while (!glfwWindowShouldClose(renderer.getWindow())) {
        float currentTime = (float)glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        binder.tick(deltaTime);

        
        renderer.renderMesh(*world_mesh.get());

        renderer.present(&interaction);
        if(interaction.world_size != size || interaction.world_steps != steps){
            size = interaction.world_size;
            steps = interaction.world_steps;
            std::cout << "\rregen with seed: " << world->getSeed() << " (" << logval++ << ")               ";
            std::flush(std::cout);
            world->regenWithSeed(world->getSeed(), {
                .begin=glm::vec2(-size/2,-size/2),
                .end=glm::vec2(size/2,size/2)
            });
        }

        if(interaction.regen){
            std::cout << "\rregen random seed" << " (" << ++logval << ")";
            std::flush(std::cout);
            world->regenWithRandomSeed({
                .begin=glm::vec2(-size/2,-size/2),
                .end=glm::vec2(size/2,size/2)
            });
            interaction.regen = false;
        }
    }
    std::cout << '\n';
    std::flush(std::cout);
    renderer.destroy();
    return 0;
}