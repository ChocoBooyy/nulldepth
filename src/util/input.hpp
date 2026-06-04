#pragma once

namespace nd {

struct InputState {
    bool moveUp    = false;
    bool moveDown  = false;
    bool moveLeft  = false;
    bool moveRight = false;
    bool fire      = false;
    bool restart   = false;
};

} // namespace nd
