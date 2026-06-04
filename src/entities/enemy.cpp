#include "enemy.hpp"

#include <cmath>

namespace {
    constexpr float kPi = 3.14159265f;
}

namespace nd {

Enemy::Enemy(Vec2 startPos, float bulletSpeedScale)
    : pos(startPos)
    , start(startPos)
    , hp(0)
    , score(0)
    , bulletScale(bulletSpeedScale)
{}

void Enemy::damage(int d) {
    hp -= d;
}

bool Enemy::alive() const {
    return hp > 0;
}

bool Enemy::offscreen() const {
    return pos.y > static_cast<float>(cfg::WINDOW_HEIGHT) + radius();
}

Vec2 Enemy::position() const {
    return pos;
}

int Enemy::scoreValue() const {
    return score;
}

Drone::Drone(Vec2 startPos, float bulletSpeedScale)
    : Enemy(startPos, bulletSpeedScale)
{
    hp    = cfg::DRONE_HP;
    score = cfg::DRONE_SCORE;
}

void Drone::update(double dt, Vec2, std::vector<Bullet>&) {
    float fdt = static_cast<float>(dt);
    age  += fdt;
    pos.x = start.x + cfg::DRONE_DRIFT_AMP * std::sin(cfg::DRONE_DRIFT_FREQ * age);
    pos.y += cfg::DRONE_DESCENT_SPEED * fdt;
}

Gunship::Gunship(Vec2 startPos, float bulletSpeedScale)
    : Enemy(startPos, bulletSpeedScale)
{
    hp    = cfg::GUNSHIP_HP;
    score = cfg::GUNSHIP_SCORE;
}

void Gunship::update(double dt, Vec2 playerPos, std::vector<Bullet>& outBullets) {
    float fdt = static_cast<float>(dt);
    age       += fdt;
    fireTimer += fdt;
    pos.y     += cfg::GUNSHIP_DESCENT_SPEED * fdt;

    if (fireTimer >= cfg::GUNSHIP_FIRE_INTERVAL) {
        fireTimer -= cfg::GUNSHIP_FIRE_INTERVAL;
        Vec2 dir   = subtract(playerPos, pos);
        float spd  = cfg::ENEMY_BULLET_BASE_SPEED * (1.0f + bulletScale);
        outBullets.push_back(makeEnemyBullet(pos, dir, spd));
    }
}

Bomber::Bomber(Vec2 startPos, float bulletSpeedScale)
    : Enemy(startPos, bulletSpeedScale)
    , velX(cfg::BOMBER_SPEED)
{
    hp    = cfg::BOMBER_HP;
    score = cfg::BOMBER_SCORE;
}

void Bomber::update(double dt, Vec2, std::vector<Bullet>& outBullets) {
    float fdt = static_cast<float>(dt);
    age       += fdt;
    fireTimer += fdt;

    pos.x += velX * fdt;
    pos.y += cfg::BOMBER_SPEED * 0.5f * fdt;

    if (pos.x - cfg::BOMBER_HALF_W <= 0.0f) {
        pos.x = cfg::BOMBER_HALF_W;
        velX  = std::abs(velX);
    } else if (pos.x + cfg::BOMBER_HALF_W >= static_cast<float>(cfg::WINDOW_WIDTH)) {
        pos.x = static_cast<float>(cfg::WINDOW_WIDTH) - cfg::BOMBER_HALF_W;
        velX  = -std::abs(velX);
    }

    if (fireTimer >= cfg::BOMBER_FIRE_INTERVAL) {
        fireTimer -= cfg::BOMBER_FIRE_INTERVAL;
        float spd  = cfg::ENEMY_BULLET_BASE_SPEED * (1.0f + bulletScale);

        Vec2 down  = {0.0f, 1.0f};
        outBullets.push_back(makeEnemyBullet(pos, down, spd));

        float left  = kPi * 0.5f + cfg::BOMBER_SPREAD_ANGLE;
        float right = kPi * 0.5f - cfg::BOMBER_SPREAD_ANGLE;
        outBullets.push_back(makeEnemyBullet(pos, fromAngle(left, 1.0f), spd));
        outBullets.push_back(makeEnemyBullet(pos, fromAngle(right, 1.0f), spd));
    }
}

std::unique_ptr<Enemy> makeEnemy(EnemyType type, Vec2 startPos, float bulletSpeedScale) {
    switch (type) {
        case EnemyType::Drone:   return std::make_unique<Drone>(startPos, bulletSpeedScale);
        case EnemyType::Gunship: return std::make_unique<Gunship>(startPos, bulletSpeedScale);
        case EnemyType::Bomber:  return std::make_unique<Bomber>(startPos, bulletSpeedScale);
    }
    return nullptr;
}

} // namespace nd
