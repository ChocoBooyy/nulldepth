#pragma once

#include "math.hpp"
#include "config.hpp"
#include <array>
#include <cstdint>

namespace nd {

struct Explosion {
    Vec2 pos;
    int  frame = 0;
    bool alive = true;
    std::array<float, cfg::EXPLOSION_SCATTER_LINES> scatterAngles{};
};

Explosion makeExplosion(Vec2 pos, std::uint32_t seed);
void updateExplosion(Explosion& e);
float explosionProgress(const Explosion& e);

} // namespace nd
