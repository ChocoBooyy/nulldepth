#pragma once

#include "math.hpp"
#include "bullet.hpp"
#include "config.hpp"

#include <vector>
#include <memory>

namespace nd {

enum class EnemyType { Drone, Gunship, Bomber };

class Enemy {
public:
    Enemy(Vec2 start, float bulletSpeedScale);
    virtual ~Enemy() = default;

    virtual void update(double dt, Vec2 playerPos, std::vector<Bullet>& outBullets) = 0;
    virtual EnemyType type() const = 0;

    void damage(int d);
    bool alive() const;
    bool offscreen() const;
    Vec2 position() const;
    virtual float radius() const = 0;
    int scoreValue() const;

protected:
    Vec2  pos;
    Vec2  start;
    int   hp;
    int   score;
    float bulletScale;
    float age       = 0.0f;
    float fireTimer = 0.0f;
};

class Drone final : public Enemy {
public:
    Drone(Vec2 start, float bulletSpeedScale);
    void update(double dt, Vec2 playerPos, std::vector<Bullet>& outBullets) override;
    EnemyType type() const override { return EnemyType::Drone; }
    float radius() const override { return cfg::DRONE_RADIUS; }
};

class Gunship final : public Enemy {
public:
    Gunship(Vec2 start, float bulletSpeedScale);
    void update(double dt, Vec2 playerPos, std::vector<Bullet>& outBullets) override;
    EnemyType type() const override { return EnemyType::Gunship; }
    float radius() const override { return cfg::GUNSHIP_HALF_H; }
};

class Bomber final : public Enemy {
public:
    Bomber(Vec2 start, float bulletSpeedScale);
    void update(double dt, Vec2 playerPos, std::vector<Bullet>& outBullets) override;
    EnemyType type() const override { return EnemyType::Bomber; }
    float radius() const override { return cfg::BOMBER_HALF_W; }

private:
    float velX;
};

std::unique_ptr<Enemy> makeEnemy(EnemyType type, Vec2 start, float bulletSpeedScale);

} // namespace nd
