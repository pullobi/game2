#pragma once
#include "Noise.h"
#include "Renderer/types.h"
#include <glm/glm.hpp>
#include <tuple>
#include <unordered_map>
#include <vector>
#include <cstdint>

struct Range2D{
    glm::vec2 begin;
    glm::vec2 end;
};

class World{

public:
    World(int seed, int steps);

    int getSeed();

    void generate(Range2D range);
    void regenWithSeed(int seed, Range2D range);
    void regenWithRandomSeed(Range2D range);
    const std::vector<Vertex>& getVertices() const;
    const std::vector<uint32_t>& getIndices() const;

private:
    int seed;
    Noise noise_gen;
    int steps;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};