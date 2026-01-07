#pragma once

#include "PathfindingAlgorithm.h"
#include <queue>
#include <unordered_map>
#include <limits>

namespace infrastructure {

/**
 * Dijkstra's algorithm implementation (uniform cost search)
 */
class Dijkstra : public PathfindingAlgorithm {
public:
    Dijkstra(std::shared_ptr<domain::Grid> grid);
    bool run() override;

private:
    struct Node {
        domain::Position position;
        int distance;

        bool operator>(const Node& other) const {
            return distance > other.distance;
        }
    };

    struct PositionHash {
        size_t operator()(const domain::Position& pos) const {
            return std::hash<int>()(pos.row) ^ (std::hash<int>()(pos.col) << 1);
        }
    };
};

} // namespace infrastructure

