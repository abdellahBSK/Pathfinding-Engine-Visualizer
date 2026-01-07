#pragma once

#include "Position.h"

namespace domain {

/**
 * Cell type in the grid
 */
enum class CellType {
    EMPTY,
    WALL,
    START,
    END,
    VISITED,
    PATH
};

/**
 * Cell in the grid
 */
struct Cell {
    Position position;
    CellType type;

    Cell(const Position& pos = Position(), CellType t = CellType::EMPTY)
        : position(pos), type(t) {}
};

} // namespace domain

