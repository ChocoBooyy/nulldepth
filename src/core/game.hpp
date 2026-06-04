#pragma once

#include "config.hpp"
#include "input.hpp"
#include "player.hpp"
#include "enemy.hpp"
#include "bullet.hpp"
#include "explosion.hpp"
#include "score.hpp"

#include <SDL.h>
#include <vector>
#include <memory>
#include <random>
#include <cstdint>

namespace nd {

enum class GameState { Playing, Dead, BetweenWaves };

class Game {
public:
    Game();
    void reset();
    void update(const InputState& in, double dt);

    GameState state() const;
    const Player& player() const;
    const std::vector<std::unique_ptr<Enemy>>& enemies() const;
    const std::vector<Bullet>& bullets() const;
    const std::vector<Explosion>& explosions() const;
    const std::vector<SDL_FPoint>& stars() const;
    int score() const;
    int highScore() const;
    int wave() const;

private:
    void spawnWave(int waveNum);
    EnemyType enemyTypeFor(int index) const;
    void updatePlaying(const InputState& in, double dt);
    void handlePlayerFire(const InputState& in);
    void updateEnemies(double dt);
    void updateBullets(double dt);
    void updateExplosions();
    void handleCollisions();
    void cullDead();
    void checkWaveCleared();
    void checkPlayerDeath();

    GameState state_;
    Player player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
    std::vector<Bullet> bullets_;
    std::vector<Explosion> explosions_;
    std::vector<SDL_FPoint> stars_;
    int score_;
    ScoreManager scores_;
    int wave_;
    float betweenWaveTimer_;
    std::mt19937 rng_;
    std::uint32_t explosionSeed_;
};

} // namespace nd
