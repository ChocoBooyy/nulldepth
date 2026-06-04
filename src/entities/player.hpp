#pragma once

#include "math.hpp"
#include "input.hpp"
#include "config.hpp"

namespace nd {

class Player {
public:
    Player();
    void reset();
    void handleInput(const InputState& in, double dt);
    void update(double dt);
    bool canFire() const;
    void onFired();
    void hit();
    bool isInvincible() const;
    bool isVisible() const;
    bool alive() const;
    Vec2 position() const;
    Vec2 muzzle() const;
    int  lives() const;

private:
    Vec2  pos;
    int   lives_          = cfg::PLAYER_START_LIVES;
    float fireCooldown    = 0.0f;
    float invincibleTimer = 0.0f;
    float flickerTimer    = 0.0f;
    bool  flickerVisible  = true;
};

} // namespace nd
