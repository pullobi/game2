#pragma once

#include "FastNoiseLite.h"

class Noise {
public:
    Noise(int seed);

    float get2D(float x, float y) const;

    void setSeed(int seed);
    void setFrequency(float freq);

private:
    FastNoiseLite noise;
};