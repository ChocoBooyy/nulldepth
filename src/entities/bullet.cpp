#include "bullet.hpp"
#include "config.hpp"

namespace nd {

void updateBullet(Bullet& b, double dt) {
    b.pos = add(b.pos, scale(b.vel, static_cast<float>(dt)));
}

bool bulletOffscreen(const Bullet& b) {
    constexpr float margin = 20.0f;
    return b.pos.x < -margin
        || b.pos.x > cfg::WINDOW_WIDTH  + margin
        || b.pos.y < -margin
        || b.pos.y > cfg::WINDOW_HEIGHT + margin;
}

Bullet makePlayerBullet(Vec2 muzzle) {
    Bullet b;
    b.pos   = muzzle;
    b.vel   = {0.0f, -cfg::PLAYER_BULLET_SPEED};
    b.owner = BulletOwner::Player;
    b.alive = true;
    return b;
}

Bullet makeEnemyBullet(Vec2 origin, Vec2 dir, float speed) {
    Bullet b;
    b.pos   = origin;
    b.vel   = scale(normalized(dir), speed);
    b.owner = BulletOwner::Enemy;
    b.alive = true;
    return b;
}

SDL_FRect playerBulletRect(const Bullet& b) {
    return {
        b.pos.x - cfg::PLAYER_BULLET_W * 0.5f,
        b.pos.y - cfg::PLAYER_BULLET_H * 0.5f,
        cfg::PLAYER_BULLET_W,
        cfg::PLAYER_BULLET_H
    };
}

} // namespace nd
