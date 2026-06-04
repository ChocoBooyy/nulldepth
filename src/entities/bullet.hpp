#pragma once

#include "math.hpp"
#include <SDL.h>

namespace nd {

enum class BulletOwner { Player, Enemy };

struct Bullet {
    Vec2 pos;
    Vec2 vel;
    BulletOwner owner = BulletOwner::Player;
    bool alive = true;
};

void updateBullet(Bullet& b, double dt);
bool bulletOffscreen(const Bullet& b);
Bullet makePlayerBullet(Vec2 muzzle);
Bullet makeEnemyBullet(Vec2 origin, Vec2 dir, float speed);
SDL_FRect playerBulletRect(const Bullet& b);

} // namespace nd
