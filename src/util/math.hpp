#pragma once

#include <cmath>

namespace nd {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

inline Vec2 add(Vec2 a, Vec2 b) {
    return {a.x + b.x, a.y + b.y};
}

inline Vec2 subtract(Vec2 a, Vec2 b) {
    return {a.x - b.x, a.y - b.y};
}

inline Vec2 scale(Vec2 v, float s) {
    return {v.x * s, v.y * s};
}

inline float length(Vec2 v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

inline Vec2 normalized(Vec2 v) {
    float len = length(v);
    if (len < 1e-6f) return {0.0f, 0.0f};
    return {v.x / len, v.y / len};
}

inline Vec2 fromAngle(float radians, float magnitude) {
    return {std::cos(radians) * magnitude, std::sin(radians) * magnitude};
}

inline float angleTo(Vec2 from, Vec2 to) {
    Vec2 d = subtract(to, from);
    return std::atan2(d.y, d.x);
}

} // namespace nd
