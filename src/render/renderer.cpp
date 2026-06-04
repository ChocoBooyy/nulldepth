#include "renderer.hpp"

#include "game.hpp"
#include "config.hpp"
#include "math.hpp"

#include <SDL2_gfxPrimitives.h>

#include <array>
#include <cctype>
#include <string>
#include <unordered_map>

namespace nd {

namespace {

using cfg::WINDOW_WIDTH;
using cfg::WINDOW_HEIGHT;

Sint16 sx(float v) { return static_cast<Sint16>(v); }

const std::unordered_map<char, std::array<std::uint8_t, 5>>& glyphTable() {
    static const std::unordered_map<char, std::array<std::uint8_t, 5>> table = {
        {'0', {7, 5, 5, 5, 7}}, {'1', {2, 6, 2, 2, 7}}, {'2', {7, 1, 7, 4, 7}},
        {'3', {7, 1, 7, 1, 7}}, {'4', {5, 5, 7, 1, 1}}, {'5', {7, 4, 7, 1, 7}},
        {'6', {7, 4, 7, 5, 7}}, {'7', {7, 1, 1, 1, 1}}, {'8', {7, 5, 7, 5, 7}},
        {'9', {7, 5, 7, 1, 7}},
        {'A', {2, 5, 7, 5, 5}}, {'C', {7, 4, 4, 4, 7}}, {'E', {7, 4, 7, 4, 7}},
        {'G', {7, 4, 5, 5, 7}}, {'H', {5, 5, 7, 5, 5}}, {'I', {7, 2, 2, 2, 7}},
        {'M', {5, 7, 5, 5, 5}}, {'N', {5, 7, 7, 5, 5}}, {'O', {7, 5, 5, 5, 7}},
        {'P', {7, 5, 7, 4, 4}},
        {'R', {7, 5, 7, 5, 5}}, {'S', {7, 4, 7, 1, 7}}, {'T', {7, 2, 2, 2, 2}},
        {'V', {5, 5, 5, 5, 2}}, {'W', {5, 5, 5, 7, 5}}, {' ', {0, 0, 0, 0, 0}},
    };
    return table;
}

int textWidth(const std::string& text, int pixel) {
    return static_cast<int>(text.size()) * 4 * pixel;
}

void drawText(SDL_Renderer* r, const std::string& text, int x, int y, int pixel, SDL_Color c) {
    const auto& table = glyphTable();
    int penX = x;
    for (char raw : text) {
        char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
        auto it = table.find(ch);
        if (it != table.end()) {
            const auto& rows = it->second;
            for (int row = 0; row < 5; ++row) {
                for (int col = 0; col < 3; ++col) {
                    if ((rows[row] >> (2 - col)) & 1) {
                        int px = penX + col * pixel;
                        int py = y + row * pixel;
                        boxRGBA(r, sx(px), sx(py), sx(px + pixel - 1), sx(py + pixel - 1),
                                c.r, c.g, c.b, c.a);
                    }
                }
            }
        }
        penX += 4 * pixel;
    }
}

void drawTextCentered(SDL_Renderer* r, const std::string& text, int cx, int y, int pixel, SDL_Color c) {
    drawText(r, text, cx - textWidth(text, pixel) / 2, y, pixel, c);
}

void drawStars(SDL_Renderer* r, const std::vector<SDL_FPoint>& stars) {
    SDL_Color c = cfg::COLOR_STAR;
    for (const auto& s : stars) {
        pixelRGBA(r, sx(s.x), sx(s.y), c.r, c.g, c.b, c.a);
    }
}

void drawThrusterGlow(SDL_Renderer* r, Vec2 p) {
    SDL_Color g = cfg::COLOR_PLAYER_GLOW;
    float baseY = p.y + cfg::PLAYER_HALF_H;
    for (int i = 0; i < 3; ++i) {
        float halfW = cfg::PLAYER_HALF_W * (0.6f - static_cast<float>(i) * 0.15f);
        float top = baseY + static_cast<float>(i) * 6.0f;
        float bottom = top + 10.0f;
        Uint8 a = static_cast<Uint8>(static_cast<float>(g.a) * (1.0f - static_cast<float>(i) * 0.3f));
        boxRGBA(r, sx(p.x - halfW), sx(top), sx(p.x + halfW), sx(bottom), g.r, g.g, g.b, a);
    }
}

void drawPlayer(SDL_Renderer* r, const Player& player) {
    if (!player.isVisible()) return;

    Vec2 p = player.position();
    drawThrusterGlow(r, p);
    SDL_Color c = cfg::COLOR_PLAYER;

    Sint16 noseX = sx(p.x);
    Sint16 noseY = sx(p.y - cfg::PLAYER_HALF_H);
    Sint16 leftX = sx(p.x - cfg::PLAYER_HALF_W);
    Sint16 rightX = sx(p.x + cfg::PLAYER_HALF_W);
    Sint16 baseY = sx(p.y + cfg::PLAYER_HALF_H);

    filledTrigonRGBA(r, noseX, noseY, leftX, baseY, rightX, baseY, c.r, c.g, c.b, c.a);
    aatrigonRGBA(r, noseX, noseY, leftX, baseY, rightX, baseY, c.r, c.g, c.b, c.a);
    aalineRGBA(r, noseX, noseY, sx(p.x), sx(p.y + cfg::PLAYER_HALF_H * 0.4f),
               cfg::COLOR_UI.r, cfg::COLOR_UI.g, cfg::COLOR_UI.b, 200);
}

void drawDrone(SDL_Renderer* r, Vec2 p, SDL_Color c) {
    Sint16 rad = sx(cfg::DRONE_RADIUS);
    filledCircleRGBA(r, sx(p.x), sx(p.y), rad, c.r, c.g, c.b, c.a);
    float reach = cfg::DRONE_RADIUS * 1.8f;
    const float diag = reach * 0.7071f;
    aalineRGBA(r, sx(p.x - diag), sx(p.y - diag), sx(p.x + diag), sx(p.y + diag), c.r, c.g, c.b, c.a);
    aalineRGBA(r, sx(p.x + diag), sx(p.y - diag), sx(p.x - diag), sx(p.y + diag), c.r, c.g, c.b, c.a);
    aalineRGBA(r, sx(p.x), sx(p.y - reach), sx(p.x), sx(p.y + reach), c.r, c.g, c.b, c.a);
    aalineRGBA(r, sx(p.x - reach), sx(p.y), sx(p.x + reach), sx(p.y), c.r, c.g, c.b, c.a);
}

void drawGunship(SDL_Renderer* r, Vec2 p, SDL_Color c) {
    std::array<Sint16, 4> vx = {sx(p.x), sx(p.x + cfg::GUNSHIP_HALF_W), sx(p.x), sx(p.x - cfg::GUNSHIP_HALF_W)};
    std::array<Sint16, 4> vy = {sx(p.y - cfg::GUNSHIP_HALF_H), sx(p.y), sx(p.y + cfg::GUNSHIP_HALF_H), sx(p.y)};
    filledPolygonRGBA(r, vx.data(), vy.data(), 4, c.r, c.g, c.b, c.a);
    aapolygonRGBA(r, vx.data(), vy.data(), 4, c.r, c.g, c.b, c.a);
}

void drawBomber(SDL_Renderer* r, Vec2 p, SDL_Color c) {
    Sint16 leftX = sx(p.x - cfg::BOMBER_HALF_W);
    Sint16 rightX = sx(p.x + cfg::BOMBER_HALF_W);
    Sint16 topY = sx(p.y - cfg::BOMBER_HALF_H);
    Sint16 apexX = sx(p.x);
    Sint16 apexY = sx(p.y + cfg::BOMBER_HALF_H);
    filledTrigonRGBA(r, leftX, topY, rightX, topY, apexX, apexY, c.r, c.g, c.b, c.a);
    aatrigonRGBA(r, leftX, topY, rightX, topY, apexX, apexY, c.r, c.g, c.b, c.a);
}

void drawEnemy(SDL_Renderer* r, const Enemy& e) {
    SDL_Color c = cfg::COLOR_ENEMY;
    switch (e.type()) {
    case EnemyType::Drone:   drawDrone(r, e.position(), c); break;
    case EnemyType::Gunship: drawGunship(r, e.position(), c); break;
    case EnemyType::Bomber:  drawBomber(r, e.position(), c); break;
    }
}

void drawBullet(SDL_Renderer* r, const Bullet& b) {
    if (b.owner == BulletOwner::Player) {
        SDL_FRect rect = playerBulletRect(b);
        SDL_Color c = cfg::COLOR_PLAYER_BULLET;
        boxRGBA(r, sx(rect.x), sx(rect.y), sx(rect.x + rect.w), sx(rect.y + rect.h), c.r, c.g, c.b, c.a);
    } else {
        SDL_Color c = cfg::COLOR_ENEMY_BULLET;
        filledCircleRGBA(r, sx(b.pos.x), sx(b.pos.y), sx(cfg::ENEMY_BULLET_RADIUS), c.r, c.g, c.b, c.a);
    }
}

void drawExplosion(SDL_Renderer* r, const Explosion& e) {
    float p = explosionProgress(e);
    Uint8 alpha = static_cast<Uint8>((1.0f - p) * 255.0f);
    float ringRadius = p * cfg::EXPLOSION_MAX_RADIUS;
    SDL_Color c = cfg::COLOR_UI;

    circleRGBA(r, sx(e.pos.x), sx(e.pos.y), sx(ringRadius), c.r, c.g, c.b, alpha);

    float inner = ringRadius * 0.5f;
    float outer = ringRadius * 0.95f;
    for (float angle : e.scatterAngles) {
        Vec2 a = add(e.pos, fromAngle(angle, inner));
        Vec2 b = add(e.pos, fromAngle(angle, outer));
        aalineRGBA(r, sx(a.x), sx(a.y), sx(b.x), sx(b.y), cfg::COLOR_ENEMY.r, cfg::COLOR_ENEMY.g,
                   cfg::COLOR_ENEMY.b, alpha);
    }
}

void drawLifeIcons(SDL_Renderer* r, int lives) {
    SDL_Color c = cfg::COLOR_PLAYER;
    const int iconHalf = 7;
    const int spacing = 20;
    const int baseX = 14;
    const int baseY = 14;
    for (int i = 0; i < lives; ++i) {
        int cx = baseX + i * spacing;
        filledTrigonRGBA(r, sx(cx + iconHalf), sx(baseY), sx(cx), sx(baseY + iconHalf * 2),
                         sx(cx + iconHalf * 2), sx(baseY + iconHalf * 2), c.r, c.g, c.b, c.a);
    }
}

void drawHud(SDL_Renderer* r, const Game& game) {
    drawLifeIcons(r, game.player().lives());
    drawTextCentered(r, "SCORE " + std::to_string(game.score()), WINDOW_WIDTH / 2, 14, 4, cfg::COLOR_UI);
    std::string waveText = "WAVE " + std::to_string(game.wave());
    drawText(r, waveText, WINDOW_WIDTH - textWidth(waveText, 4) - 14, 14, 4, cfg::COLOR_UI);
}

void drawGameOver(SDL_Renderer* r, const Game& game) {
    boxRGBA(r, 0, 0, sx(WINDOW_WIDTH), sx(WINDOW_HEIGHT), 0, 0, 0, 170);
    int cx = WINDOW_WIDTH / 2;
    drawTextCentered(r, "GAME OVER", cx, WINDOW_HEIGHT / 2 - 110, 9, cfg::COLOR_ENEMY);
    drawTextCentered(r, "SCORE " + std::to_string(game.score()), cx, WINDOW_HEIGHT / 2 - 10, 5, cfg::COLOR_UI);
    drawTextCentered(r, "HI " + std::to_string(game.highScore()), cx, WINDOW_HEIGHT / 2 + 40, 5, cfg::COLOR_UI);
    drawTextCentered(r, "PRESS ENTER TO RESTART", cx, WINDOW_HEIGHT / 2 + 110, 4, cfg::COLOR_PLAYER);
}

void drawWaveBanner(SDL_Renderer* r, const Game& game) {
    drawTextCentered(r, "WAVE " + std::to_string(game.wave() + 1), WINDOW_WIDTH / 2,
                     WINDOW_HEIGHT / 2 - 20, 8, cfg::COLOR_PLAYER);
}

} // anonymous namespace

Renderer::Renderer(SDL_Renderer* sdl) : sdl_(sdl) {}

void Renderer::drawFrame(const Game& game) {
    SDL_Color bg = cfg::COLOR_BG;
    SDL_SetRenderDrawColor(sdl_, bg.r, bg.g, bg.b, bg.a);
    SDL_RenderClear(sdl_);

    drawStars(sdl_, game.stars());

    for (const auto& e : game.explosions()) drawExplosion(sdl_, e);
    for (const auto& e : game.enemies()) drawEnemy(sdl_, *e);
    for (const auto& b : game.bullets()) drawBullet(sdl_, b);

    drawPlayer(sdl_, game.player());
    drawHud(sdl_, game);

    if (game.state() == GameState::BetweenWaves) drawWaveBanner(sdl_, game);
    if (game.state() == GameState::Dead) drawGameOver(sdl_, game);

    SDL_RenderPresent(sdl_);
}

} // namespace nd
