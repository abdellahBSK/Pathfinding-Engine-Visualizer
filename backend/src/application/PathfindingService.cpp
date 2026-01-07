#include "application/PathfindingService.h"
#include "infrastructure/algorithms/BFS.h"
#include "infrastructure/algorithms/Dijkstra.h"
#include "infrastructure/algorithms/AStar.h"
#include <memory>

namespace application {

PathfindingService::SolveResponse PathfindingService::solve(const SolveRequest& request) {
    SolveResponse response;

    if (!request.grid || !request.grid->hasStart() || !request.grid->hasEnd()) {
        response.found = false;
        return response;
    }

    std::unique_ptr<infrastructure::PathfindingAlgorithm> algorithm;

    if (request.algorithm == "BFS") {
        algorithm = std::make_unique<infrastructure::BFS>(request.grid);
    } else if (request.algorithm == "DIJKSTRA") {
        algorithm = std::make_unique<infrastructure::Dijkstra>(request.grid);
    } else if (request.algorithm == "A_STAR") {
        algorithm = std::make_unique<infrastructure::AStar>(request.grid);
    } else {
        response.found = false;
        return response;
    }

    bool found = algorithm->run();
    auto stats = algorithm->getStats();
    
    response.steps = algorithm->getSteps();
    response.nodesVisited = stats.nodesVisited;
    response.pathLength = stats.pathLength;
    response.executionTime = stats.executionTime;
    response.found = found;

    return response;
}

} // namespace application

