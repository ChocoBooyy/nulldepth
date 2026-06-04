#include "explosion.hpp"

#include <random>
#include <cmath>

namespace nd {

Explosion makeExplosion(Vec2 pos, std::uint32_t seed) {
    Explosion e;
    e.pos   = pos;
    e.frame = 0;
    e.alive = true;

    std::mt19937 rng(seed);
    const float step = (2.0f * 3.14159265f) / cfg::EXPLOSION_SCATTER_LINES;
    std::uniform_real_distribution<float> jitter(-step * 0.4f, step * 0.4f);
    for (int i = 0; i < cfg::EXPLOSION_SCATTER_LINES; ++i) {
        e.scatterAngles[i] = step * static_cast<float>(i) + jitter(rng);
    }
    return e;
}

void updateExplosion(Explosion& e) {
    if (!e.alive) return;
    ++e.frame;
    if (e.frame >= cfg::EXPLOSION_FRAMES) {
        e.alive = false;
    }
}

float explosionProgress(const Explosion& e) {
    return static_cast<float>(e.frame) / static_cast<float>(cfg::EXPLOSION_FRAMES);
}

} // namespace nd
