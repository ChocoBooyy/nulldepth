#include "game.hpp"
#include "config.hpp"

#include <algorithm>
#include <cmath>

namespace nd {

using cfg::WINDOW_WIDTH;
using cfg::WINDOW_HEIGHT;
using cfg::STAR_COUNT;
using cfg::BETWEEN_WAVE_PAUSE;
using cfg::WAVE_BASE_ENEMIES;
using cfg::WAVE_ENEMY_INCREMENT;
using cfg::WAVE_BULLET_SPEED_SCALE;
using cfg::PLAYER_HALF_W;
using cfg::ENEMY_BULLET_RADIUS;

namespace {

bool circleVsCircle(Vec2 a, float ra, Vec2 b, float rb) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dist2 = dx * dx + dy * dy;
    float sum = ra + rb;
    return dist2 <= sum * sum;
}

bool aabbVsCircle(SDL_FRect rect, Vec2 center, float radius) {
    float cx = center.x;
    float cy = center.y;
    float nearX = std::fmax(rect.x, std::fmin(cx, rect.x + rect.w));
    float nearY = std::fmax(rect.y, std::fmin(cy, rect.y + rect.h));
    float dx = cx - nearX;
    float dy = cy - nearY;
    return (dx * dx + dy * dy) <= (radius * radius);
}

} // anonymous namespace

Game::Game()
    : score_(0)
    , wave_(1)
    , betweenWaveTimer_(0.0f)
    , explosionSeed_(1)
{
    reset();
}

void Game::reset() {
    enemies_.clear();
    bullets_.clear();
    explosions_.clear();
    stars_.clear();
    player_.reset();
    score_ = 0;
    wave_ = 1;
    betweenWaveTimer_ = 0.0f;
    explosionSeed_ = 1;

    rng_.seed(std::random_device{}());
    std::uniform_real_distribution<float> distX(0.0f, static_cast<float>(WINDOW_WIDTH));
    std::uniform_real_distribution<float> distY(0.0f, static_cast<float>(WINDOW_HEIGHT));
    stars_.reserve(STAR_COUNT);
    for (int i = 0; i < STAR_COUNT; ++i) {
        stars_.push_back({distX(rng_), distY(rng_)});
    }

    state_ = GameState::Playing;
    spawnWave(wave_);
}

void Game::spawnWave(int waveNum) {
    enemies_.clear();
    int count = WAVE_BASE_ENEMIES + (waveNum - 1) * WAVE_ENEMY_INCREMENT;
    float speedScale = 1.0f + WAVE_BULLET_SPEED_SCALE * static_cast<float>(waveNum - 1);

    const int perRow = 6;
    const float marginX = 90.0f;
    const float rowSpacing = 66.0f;
    const float usableWidth = static_cast<float>(WINDOW_WIDTH) - 2.0f * marginX;

    for (int i = 0; i < count; ++i) {
        int row = i / perRow;
        int col = i % perRow;
        int rowCount = std::min(perRow, count - row * perRow);

        float x = (rowCount == 1)
            ? static_cast<float>(WINDOW_WIDTH) * 0.5f
            : marginX + usableWidth * (static_cast<float>(col) / static_cast<float>(rowCount - 1));
        float y = -40.0f - static_cast<float>(row) * rowSpacing;

        enemies_.push_back(makeEnemy(enemyTypeFor(i), Vec2{x, y}, speedScale));
    }
}

EnemyType Game::enemyTypeFor(int index) const {
    switch (index % 3) {
    case 0:  return EnemyType::Drone;
    case 1:  return EnemyType::Gunship;
    default: return EnemyType::Bomber;
    }
}

void Game::update(const InputState& in, double dt) {
    switch (state_) {
    case GameState::Playing:
        updatePlaying(in, dt);
        break;
    case GameState::Dead:
        if (in.restart) reset();
        break;
    case GameState::BetweenWaves:
        betweenWaveTimer_ -= static_cast<float>(dt);
        if (betweenWaveTimer_ <= 0.0f) {
            ++wave_;
            spawnWave(wave_);
            state_ = GameState::Playing;
        }
        break;
    }
}

void Game::updatePlaying(const InputState& in, double dt) {
    player_.handleInput(in, dt);
    player_.update(dt);
    handlePlayerFire(in);
    updateEnemies(dt);
    updateBullets(dt);
    updateExplosions();
    handleCollisions();
    cullDead();
    checkWaveCleared();
    checkPlayerDeath();
}

void Game::handlePlayerFire(const InputState& in) {
    if (in.fire && player_.canFire()) {
        bullets_.push_back(makePlayerBullet(player_.muzzle()));
        player_.onFired();
    }
}

void Game::updateEnemies(double dt) {
    Vec2 playerPos = player_.position();
    for (auto& e : enemies_) {
        e->update(dt, playerPos, bullets_);
    }
}

void Game::updateBullets(double dt) {
    for (auto& b : bullets_) {
        updateBullet(b, dt);
    }
}

void Game::updateExplosions() {
    for (auto& ex : explosions_) {
        updateExplosion(ex);
    }
}

void Game::handleCollisions() {
    Vec2 playerPos = player_.position();

    for (auto& b : bullets_) {
        if (!b.alive) continue;

        if (b.owner == BulletOwner::Player) {
            SDL_FRect rect = playerBulletRect(b);
            for (auto& e : enemies_) {
                if (!e->alive()) continue;
                if (aabbVsCircle(rect, e->position(), e->radius())) {
                    b.alive = false;
                    e->damage(1);
                    if (!e->alive()) {
                        score_ += e->scoreValue();
                        explosions_.push_back(makeExplosion(e->position(), explosionSeed_++));
                    }
                    break;
                }
            }
        } else {
            Vec2 bulletPos = b.pos;
            if (circleVsCircle(bulletPos, ENEMY_BULLET_RADIUS, playerPos, PLAYER_HALF_W)) {
                b.alive = false;
                if (!player_.isInvincible()) {
                    player_.hit();
                    explosions_.push_back(makeExplosion(playerPos, explosionSeed_++));
                }
            }
        }
    }
}

void Game::cullDead() {
    bullets_.erase(
        std::remove_if(bullets_.begin(), bullets_.end(), [](const Bullet& b) {
            return !b.alive || bulletOffscreen(b);
        }),
        bullets_.end()
    );

    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(), [](const std::unique_ptr<Enemy>& e) {
            return !e->alive() || e->offscreen();
        }),
        enemies_.end()
    );

    explosions_.erase(
        std::remove_if(explosions_.begin(), explosions_.end(), [](const Explosion& ex) {
            return !ex.alive;
        }),
        explosions_.end()
    );
}

void Game::checkWaveCleared() {
    if (state_ == GameState::Playing && enemies_.empty()) {
        state_ = GameState::BetweenWaves;
        betweenWaveTimer_ = BETWEEN_WAVE_PAUSE;
    }
}

void Game::checkPlayerDeath() {
    if (!player_.alive()) {
        state_ = GameState::Dead;
        scores_.submit(score_);
    }
}

GameState Game::state() const { return state_; }
const Player& Game::player() const { return player_; }
const std::vector<std::unique_ptr<Enemy>>& Game::enemies() const { return enemies_; }
const std::vector<Bullet>& Game::bullets() const { return bullets_; }
const std::vector<Explosion>& Game::explosions() const { return explosions_; }
const std::vector<SDL_FPoint>& Game::stars() const { return stars_; }
int Game::score() const { return score_; }
int Game::highScore() const { return scores_.highScore(); }
int Game::wave() const { return wave_; }

} // namespace nd
