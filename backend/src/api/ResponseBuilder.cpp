#include "api/ResponseBuilder.h"
#include "domain/Cell.h"
#include <sstream>
#include <iomanip>

namespace api {

std::string ResponseBuilder::build(const application::PathfindingService::SolveResponse& response) {
    std::ostringstream json;
    json << std::fixed << std::setprecision(2);
    
    json << "{\n";
    json << "  \"found\": " << (response.found ? "true" : "false") << ",\n";
    json << "  \"stats\": {\n";
    json << "    \"nodesVisited\": " << response.nodesVisited << ",\n";
    json << "    \"pathLength\": " << response.pathLength << ",\n";
    json << "    \"executionTime\": " << response.executionTime << "\n";
    json << "  },\n";
    json << "  \"steps\": [\n";
    
    for (size_t i = 0; i < response.steps.size(); ++i) {
        const auto& step = response.steps[i];
        json << "    {\n";
        json << "      \"row\": " << step.position.row << ",\n";
        json << "      \"col\": " << step.position.col << ",\n";
        json << "      \"type\": \"";
        
        if (step.type == domain::CellType::VISITED) {
            json << "VISITED";
        } else if (step.type == domain::CellType::PATH) {
            json << "PATH";
        }
        
        json << "\",\n";
        json << "      \"timestamp\": " << step.timestamp << "\n";
        json << "    }";
        
        if (i < response.steps.size() - 1) {
            json << ",";
        }
        json << "\n";
    }
    
    json << "  ]\n";
    json << "}";
    
    return json.str();
}

} // namespace api

