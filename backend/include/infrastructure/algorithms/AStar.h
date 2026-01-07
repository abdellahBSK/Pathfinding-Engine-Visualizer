#pragma once

#include "PathfindingAlgorithm.h"
#include <queue>
#include <unordered_map>
#include <cmath>

namespace infrastructure {

/**
 * A* algorithm implementation with Manhattan heuristic
 */
class AStar : public PathfindingAlgorithm {
public:
    AStar(std::shared_ptr<domain::Grid> grid);
    bool run() override;

private:
    struct Node {
        domain::Position position;
        int f;  // f = g + h
        int g;  // cost from start
        int h;  // heuristic to end

        bool operator>(const Node& other) const {
            return f > other.f;
        }
    };

    struct PositionHash {
        size_t operator()(const domain::Position& pos) const {
            return std::hash<int>()(pos.row) ^ (std::hash<int>()(pos.col) << 1);
        }
    };

    /**
     * Manhattan distance heuristic
     */
    int heuristic(const domain::Position& a, const domain::Position& b) const {
        return std::abs(a.row - b.row) + std::abs(a.col - b.col);
    }
};

} // namespace infrastructure

