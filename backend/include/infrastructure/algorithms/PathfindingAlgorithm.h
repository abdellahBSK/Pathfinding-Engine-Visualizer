#pragma once

#include <vector>
#include <memory>
#include "domain/Step.h"
#include "domain/Grid.h"

namespace infrastructure {

/**
 * Base interface for pathfinding algorithms
 */
class PathfindingAlgorithm {
public:
    virtual ~PathfindingAlgorithm() = default;

    /**
     * Run the algorithm and generate steps
     * @return true if path was found, false otherwise
     */
    virtual bool run() = 0;

    /**
     * Get all steps generated during execution
     */
    const std::vector<domain::Step>& getSteps() const { return steps_; }

    /**
     * Get statistics about the execution
     */
    struct Stats {
        int nodesVisited = 0;
        int pathLength = 0;
        double executionTime = 0.0;  // in milliseconds
        bool found = false;
    };

    const Stats& getStats() const { return stats_; }

protected:
    std::vector<domain::Step> steps_;
    Stats stats_;
    std::shared_ptr<domain::Grid> grid_;
    
    /**
     * Get neighboring positions (4-directional)
     */
    std::vector<domain::Position> getNeighbors(const domain::Position& pos) const;
};

} // namespace infrastructure

