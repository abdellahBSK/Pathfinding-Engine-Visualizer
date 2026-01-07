#pragma once

#include "Position.h"
#include "Cell.h"

namespace domain {

/**
 * A single step in the pathfinding algorithm execution
 */
struct Step {
    Position position;
    CellType type;  // VISITED or PATH
    int timestamp;  // Relative time in the animation sequence

    Step(const Position& pos, CellType t, int ts = 0)
        : position(pos), type(t), timestamp(ts) {}
};

} // namespace domain

