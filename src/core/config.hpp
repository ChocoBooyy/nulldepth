#pragma once

#include <SDL.h>
#include <cstdint>

namespace nd {

using EntityId = std::uint32_t;

namespace cfg {

inline constexpr int WINDOW_WIDTH = 1280;
inline constexpr int WINDOW_HEIGHT = 720;
inline constexpr const char* WINDOW_TITLE = "Nulldepth";
inline constexpr int TARGET_FPS = 60;
inline constexpr double FIXED_DT = 1.0 / 60.0;

inline constexpr SDL_Color COLOR_BG = {10, 10, 15, 255};
inline constexpr SDL_Color COLOR_STAR = {180, 180, 200, 255};
inline constexpr SDL_Color COLOR_PLAYER = {96, 239, 255, 255};
inline constexpr SDL_Color COLOR_PLAYER_GLOW = {96, 239, 255, 70};
inline constexpr SDL_Color COLOR_PLAYER_BULLET = {96, 239, 255, 255};
inline constexpr SDL_Color COLOR_ENEMY = {255, 96, 96, 255};
inline constexpr SDL_Color COLOR_ENEMY_BULLET = {255, 96, 96, 255};
inline constexpr SDL_Color COLOR_UI = {235, 235, 245, 255};

inline constexpr float PLAYER_SPEED = 360.0f;
inline constexpr float PLAYER_HALF_W = 14.0f;
inline constexpr float PLAYER_HALF_H = 18.0f;
inline constexpr int PLAYER_START_LIVES = 3;
inline constexpr float PLAYER_FIRE_COOLDOWN = 0.22f;
inline constexpr float PLAYER_INVINCIBLE_TIME = 1.5f;
inline constexpr float PLAYER_FLICKER_PERIOD = 0.1f;

inline constexpr float PLAYER_BULLET_SPEED = 720.0f;
inline constexpr float PLAYER_BULLET_W = 3.0f;
inline constexpr float PLAYER_BULLET_H = 14.0f;
inline constexpr float ENEMY_BULLET_BASE_SPEED = 220.0f;
inline constexpr float ENEMY_BULLET_RADIUS = 4.0f;

inline constexpr float DRONE_RADIUS = 12.0f;
inline constexpr float DRONE_DESCENT_SPEED = 40.0f;
inline constexpr float DRONE_DRIFT_AMP = 90.0f;
inline constexpr float DRONE_DRIFT_FREQ = 1.6f;
inline constexpr int DRONE_HP = 1;
inline constexpr int DRONE_SCORE = 100;

inline constexpr float GUNSHIP_HALF_W = 12.0f;
inline constexpr float GUNSHIP_HALF_H = 20.0f;
inline constexpr float GUNSHIP_DESCENT_SPEED = 70.0f;
inline constexpr float GUNSHIP_FIRE_INTERVAL = 1.8f;
inline constexpr int GUNSHIP_HP = 2;
inline constexpr int GUNSHIP_SCORE = 150;

inline constexpr float BOMBER_HALF_W = 26.0f;
inline constexpr float BOMBER_HALF_H = 14.0f;
inline constexpr float BOMBER_SPEED = 50.0f;
inline constexpr float BOMBER_FIRE_INTERVAL = 2.6f;
inline constexpr float BOMBER_SPREAD_ANGLE = 0.35f;
inline constexpr int BOMBER_HP = 3;
inline constexpr int BOMBER_SCORE = 250;

inline constexpr int EXPLOSION_FRAMES = 20;
inline constexpr float EXPLOSION_MAX_RADIUS = 34.0f;
inline constexpr int EXPLOSION_SCATTER_LINES = 6;

inline constexpr int WAVE_BASE_ENEMIES = 4;
inline constexpr int WAVE_ENEMY_INCREMENT = 2;
inline constexpr float WAVE_BULLET_SPEED_SCALE = 0.06f;
inline constexpr float BETWEEN_WAVE_PAUSE = 2.0f;

inline constexpr int STAR_COUNT = 120;

} // namespace cfg
} // namespace nd
