#pragma once

#include <vector>
#include <memory>
#include "Cell.h"
#include "Position.h"

namespace domain {

/**
 * Grid representing the pathfinding environment
 */
class Grid {
public:
    Grid(int rows, int cols);
    
    int getRows() const { return rows_; }
    int getCols() const { return cols_; }
    
    bool isValidPosition(int row, int col) const;
    bool isValidPosition(const Position& pos) const;
    
    CellType getCellType(int row, int col) const;
    CellType getCellType(const Position& pos) const;
    
    void setCellType(int row, int col, CellType type);
    void setCellType(const Position& pos, CellType type);
    
    Position getStartPosition() const { return start_; }
    Position getEndPosition() const { return end_; }
    
    bool hasStart() const { return start_.row >= 0; }
    bool hasEnd() const { return end_.row >= 0; }

private:
    int rows_;
    int cols_;
    std::vector<std::vector<CellType>> cells_;
    Position start_;  // (-1, -1) if not set
    Position end_;    // (-1, -1) if not set
};

} // namespace domain

