#pragma once

#include "PathfindingAlgorithm.h"
#include <queue>
#include <unordered_set>

namespace infrastructure {

/**
 * Breadth-First Search algorithm implementation
 */
class BFS : public PathfindingAlgorithm {
public:
    BFS(std::shared_ptr<domain::Grid> grid);
    bool run() override;

private:
    struct PositionHash {
        size_t operator()(const domain::Position& pos) const {
            return std::hash<int>()(pos.row) ^ (std::hash<int>()(pos.col) << 1);
        }
    };
};

} // namespace infrastructure

