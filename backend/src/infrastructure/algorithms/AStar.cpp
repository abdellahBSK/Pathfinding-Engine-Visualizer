#include "infrastructure/algorithms/AStar.h"
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <cmath>

namespace infrastructure {

AStar::AStar(std::shared_ptr<domain::Grid> grid) {
    grid_ = grid;
}

bool AStar::run() {
    auto startTime = std::chrono::high_resolution_clock::now();
    steps_.clear();
    stats_ = Stats();

    if (!grid_ || !grid_->hasStart() || !grid_->hasEnd()) {
        stats_.found = false;
        return false;
    }

    domain::Position start = grid_->getStartPosition();
    domain::Position end = grid_->getEndPosition();

    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openSet;
    std::unordered_map<domain::Position, int, PositionHash> gScore;
    std::unordered_map<domain::Position, domain::Position, PositionHash> parent;
    std::unordered_map<domain::Position, bool, PositionHash> inOpenSet;

    gScore[start] = 0;
    int hStart = heuristic(start, end);
    openSet.push({start, hStart, 0, hStart});
    inOpenSet[start] = true;
    
    int timestamp = 0;

    while (!openSet.empty()) {
        Node current = openSet.top();
        openSet.pop();
        inOpenSet[current.position] = false;

        if (current.position == end) {
            // Reconstruct path
            std::vector<domain::Position> path;
            domain::Position node = end;
            
            while (node != start) {
                path.push_back(node);
                node = parent[node];
            }
            path.push_back(start);
            std::reverse(path.begin(), path.end());

            // Mark path cells
            for (size_t i = 1; i < path.size() - 1; ++i) {
                steps_.emplace_back(path[i], domain::CellType::PATH, timestamp++);
            }

            stats_.found = true;
            stats_.pathLength = static_cast<int>(path.size()) - 1;
            break;
        }

        // Mark as visited (except start)
        if (current.position != start) {
            steps_.emplace_back(current.position, domain::CellType::VISITED, timestamp++);
        }

        // Explore neighbors
        auto neighbors = getNeighbors(current.position);
        for (const auto& neighbor : neighbors) {
            int tentativeG = gScore[current.position] + 1;  // Uniform cost

            if (gScore.find(neighbor) == gScore.end() || tentativeG < gScore[neighbor]) {
                parent[neighbor] = current.position;
                gScore[neighbor] = tentativeG;
                
                int h = heuristic(neighbor, end);
                int f = tentativeG + h;

                if (!inOpenSet[neighbor]) {
                    openSet.push({neighbor, f, tentativeG, h});
                    inOpenSet[neighbor] = true;
                }
            }
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    stats_.executionTime = duration.count() / 1000.0;  // Convert to milliseconds
    stats_.nodesVisited = static_cast<int>(gScore.size());

    return stats_.found;
}

} // namespace infrastructure

