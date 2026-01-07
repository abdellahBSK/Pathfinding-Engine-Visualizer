#pragma once

#include <memory>
#include <string>
#include "domain/Grid.h"
#include "domain/Step.h"

namespace application {

/**
 * Service for pathfinding operations
 */
class PathfindingService {
public:
    struct SolveRequest {
        std::string algorithm;  // "BFS", "DIJKSTRA", "A_STAR"
        std::shared_ptr<domain::Grid> grid;
    };

    struct SolveResponse {
        std::vector<domain::Step> steps;
        int nodesVisited = 0;
        int pathLength = 0;
        double executionTime = 0.0;
        bool found = false;
    };

    /**
     * Solve pathfinding problem
     */
    SolveResponse solve(const SolveRequest& request);
};

} // namespace application

