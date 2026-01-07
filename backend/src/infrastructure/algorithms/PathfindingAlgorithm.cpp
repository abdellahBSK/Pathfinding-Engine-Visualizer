#include "infrastructure/algorithms/PathfindingAlgorithm.h"

namespace infrastructure {

std::vector<domain::Position> PathfindingAlgorithm::getNeighbors(const domain::Position& pos) const {
    std::vector<domain::Position> neighbors;
    
    if (!grid_) return neighbors;
    
    // 4-directional movement: up, down, left, right
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    for (int i = 0; i < 4; ++i) {
        domain::Position neighbor(pos.row + directions[i][0], pos.col + directions[i][1]);
        if (grid_->isValidPosition(neighbor) && 
            grid_->getCellType(neighbor) != domain::CellType::WALL) {
            neighbors.push_back(neighbor);
        }
    }
    
    return neighbors;
}

} // namespace infrastructure

