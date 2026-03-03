#include "World.h"
#include "World/Noise.h"
#include <iostream>

World::World(int seed, int steps)
    : seed(seed), steps(static_cast<int>(steps)), noise_gen(seed) {
}

int World::getSeed() {
    return seed;
}

const std::vector<Vertex>& World::getVertices() const {
    return vertices;
}

const std::vector<uint32_t>& World::getIndices() const {
    return indices;
}

void World::generate(Range2D range) {
    vertices.clear();
    indices.clear();

    if (steps <= 0) {
        std::cerr << "World::generate: steps must be > 0\n";
        return;
    }


    float stepSizeX = (range.end.x - range.begin.x) / static_cast<float>(steps);
    float stepSizeY = (range.end.y - range.begin.y) / static_cast<float>(steps);

    int width = steps + 1;
    int height = steps + 1;

    vertices.reserve(width * height);
    indices.reserve(steps * steps * 6);


    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float fx = range.begin.x + x * stepSizeX;
            float fy = range.begin.y + y * stepSizeY;

            float h = noise_gen.get2D(fx, fy);

            Vertex v{};
            v.position = {fx, h, fy};
            v.normal = {0.0f, 1.0f, 0.0f};
            v.uv = {x / static_cast<float>(steps), y / static_cast<float>(steps)};

            vertices.push_back(v);
        }
    }

    for (int y = 0; y < steps; y++) {
        for (int x = 0; x < steps; x++) {
            uint32_t a = static_cast<uint32_t>(x + y * width);
            uint32_t b = static_cast<uint32_t>((x + 1) + y * width);
            uint32_t c = static_cast<uint32_t>(x + (y + 1) * width);
            uint32_t d = static_cast<uint32_t>((x + 1) + (y + 1) * width);

            indices.push_back(a);
            indices.push_back(c);
            indices.push_back(b);

            indices.push_back(b);
            indices.push_back(c);
            indices.push_back(d);
        }
    }
}


void World::regenWithSeed(int newSeed, Range2D range){
    this->seed = newSeed;
    noise_gen = Noise(this->seed); // reset the noise generator with new seed
    generate(range);
}

void World::regenWithRandomSeed(Range2D range){
    this->seed = random();
    noise_gen = Noise(this->seed); // reset the noise generator
    generate(range);
}