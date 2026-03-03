#include "Noise.h"
#include <cstdlib>

Noise::Noise(int seed) {
    noise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    noise.SetFrequency(0.4f);

    noise.SetSeed(seed == 0 ? rand() : seed);
}

float Noise::get2D(float x, float y) const {
    return noise.GetNoise(x, y);
}


void Noise::setSeed(int seed) {
    noise.SetSeed(seed);
}

void Noise::setFrequency(float freq) {
    noise.SetFrequency(freq);
}