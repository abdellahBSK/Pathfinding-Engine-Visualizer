#include "domain/Grid.h"

namespace domain {

Grid::Grid(int rows, int cols)
    : rows_(rows), cols_(cols), start_(-1, -1), end_(-1, -1) {
    cells_.resize(rows_);
    for (int i = 0; i < rows_; ++i) {
        cells_[i].resize(cols_, CellType::EMPTY);
    }
}

bool Grid::isValidPosition(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

bool Grid::isValidPosition(const Position& pos) const {
    return isValidPosition(pos.row, pos.col);
}

CellType Grid::getCellType(int row, int col) const {
    if (!isValidPosition(row, col)) {
        return CellType::WALL;  // Invalid positions are treated as walls
    }
    return cells_[row][col];
}

CellType Grid::getCellType(const Position& pos) const {
    return getCellType(pos.row, pos.col);
}

void Grid::setCellType(int row, int col, CellType type) {
    if (!isValidPosition(row, col)) {
        return;
    }

    Position pos(row, col);
    
    // Handle special cell types
    if (type == CellType::START) {
        // Clear old start
        if (hasStart()) {
            cells_[start_.row][start_.col] = CellType::EMPTY;
        }
        start_ = pos;
    } else if (type == CellType::END) {
        // Clear old end
        if (hasEnd()) {
            cells_[end_.row][end_.col] = CellType::EMPTY;
        }
        end_ = pos;
    } else {
        // Clear special cells if overwriting
        if (pos == start_) {
            start_ = Position(-1, -1);
        }
        if (pos == end_) {
            end_ = Position(-1, -1);
        }
    }

    cells_[row][col] = type;
}

void Grid::setCellType(const Position& pos, CellType type) {
    setCellType(pos.row, pos.col, type);
}

} // namespace domain

