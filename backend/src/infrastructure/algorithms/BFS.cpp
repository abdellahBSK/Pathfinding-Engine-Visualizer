#include "infrastructure/algorithms/BFS.h"
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <chrono>

namespace infrastructure {

BFS::BFS(std::shared_ptr<domain::Grid> grid) {
    grid_ = grid;
}

bool BFS::run() {
    auto startTime = std::chrono::high_resolution_clock::now();
    steps_.clear();
    stats_ = Stats();

    if (!grid_ || !grid_->hasStart() || !grid_->hasEnd()) {
        stats_.found = false;
        return false;
    }

    domain::Position start = grid_->getStartPosition();
    domain::Position end = grid_->getEndPosition();

    std::queue<domain::Position> queue;
    std::unordered_set<domain::Position, PositionHash> visited;
    std::unordered_map<domain::Position, domain::Position, PositionHash> parent;

    queue.push(start);
    visited.insert(start);
    int timestamp = 0;

    while (!queue.empty()) {
        domain::Position current = queue.front();
        queue.pop();

        if (current == end) {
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
        if (current != start) {
            steps_.emplace_back(current, domain::CellType::VISITED, timestamp++);
        }

        // Explore neighbors
        auto neighbors = getNeighbors(current);
        for (const auto& neighbor : neighbors) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                parent[neighbor] = current;
                queue.push(neighbor);
            }
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
    stats_.executionTime = duration.count() / 1000.0;  // Convert to milliseconds
    stats_.nodesVisited = static_cast<int>(visited.size());

    return stats_.found;
}

} // namespace infrastructure

