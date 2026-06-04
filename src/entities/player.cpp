#include "player.hpp"

#include <algorithm>
#include <cmath>

namespace nd {

namespace {

constexpr float kStartX = cfg::WINDOW_WIDTH  * 0.5f;
constexpr float kStartY = cfg::WINDOW_HEIGHT - 80.0f;

} // namespace

Player::Player() {
    reset();
}

void Player::reset() {
    pos            = {kStartX, kStartY};
    lives_         = cfg::PLAYER_START_LIVES;
    fireCooldown   = 0.0f;
    invincibleTimer = 0.0f;
    flickerTimer   = 0.0f;
    flickerVisible = true;
}

void Player::handleInput(const InputState& in, double dt) {
    float dx = 0.0f;
    float dy = 0.0f;
    if (in.moveUp)    dy -= 1.0f;
    if (in.moveDown)  dy += 1.0f;
    if (in.moveLeft)  dx -= 1.0f;
    if (in.moveRight) dx += 1.0f;

    Vec2 dir = normalized({dx, dy});
    float fdx = dir.x * cfg::PLAYER_SPEED * static_cast<float>(dt);
    float fdy = dir.y * cfg::PLAYER_SPEED * static_cast<float>(dt);

    pos.x = std::clamp(pos.x + fdx,
                       cfg::PLAYER_HALF_W,
                       static_cast<float>(cfg::WINDOW_WIDTH)  - cfg::PLAYER_HALF_W);
    pos.y = std::clamp(pos.y + fdy,
                       cfg::PLAYER_HALF_H,
                       static_cast<float>(cfg::WINDOW_HEIGHT) - cfg::PLAYER_HALF_H);
}

void Player::update(double dt) {
    float fdt = static_cast<float>(dt);

    if (fireCooldown > 0.0f) {
        fireCooldown -= fdt;
        if (fireCooldown < 0.0f) fireCooldown = 0.0f;
    }

    if (invincibleTimer > 0.0f) {
        invincibleTimer -= fdt;

        flickerTimer += fdt;
        if (flickerTimer >= cfg::PLAYER_FLICKER_PERIOD) {
            flickerTimer -= cfg::PLAYER_FLICKER_PERIOD;
            flickerVisible = !flickerVisible;
        }

        if (invincibleTimer <= 0.0f) {
            invincibleTimer = 0.0f;
            flickerVisible  = true;
        }
    }
}

bool Player::canFire() const {
    return fireCooldown <= 0.0f;
}

void Player::onFired() {
    fireCooldown = cfg::PLAYER_FIRE_COOLDOWN;
}

void Player::hit() {
    if (invincibleTimer > 0.0f) return;
    --lives_;
    if (lives_ < 0) lives_ = 0;
    invincibleTimer = cfg::PLAYER_INVINCIBLE_TIME;
    flickerTimer    = 0.0f;
    flickerVisible  = true;
}

bool Player::isInvincible() const {
    return invincibleTimer > 0.0f;
}

bool Player::isVisible() const {
    if (!isInvincible()) return true;
    return flickerVisible;
}

bool Player::alive() const {
    return lives_ > 0;
}

Vec2 Player::position() const {
    return pos;
}

Vec2 Player::muzzle() const {
    return {pos.x, pos.y - cfg::PLAYER_HALF_H};
}

int Player::lives() const {
    return lives_;
}

} // namespace nd
