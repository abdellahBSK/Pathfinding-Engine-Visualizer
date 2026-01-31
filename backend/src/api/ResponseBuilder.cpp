#include "api/ResponseBuilder.h"
#include "domain/Cell.h"
#include <nlohmann/json.hpp>

namespace api {

using json = nlohmann::json;

std::string ResponseBuilder::build(
    const application::PathfindingService::SolveResponse &response) {
  json j;
  j["found"] = response.found;

  j["stats"] = {{"nodesVisited", response.nodesVisited},
                {"pathLength", response.pathLength},
                {"executionTime", response.executionTime}};

  j["steps"] = json::array();

  for (const auto &step : response.steps) {
    std::string typeStr;
    if (step.type == domain::CellType::VISITED) {
      typeStr = "VISITED";
    } else if (step.type == domain::CellType::PATH) {
      typeStr = "PATH";
    } else {
      // Should not happen for steps usually, but good fallback
      typeStr = "UNKNOWN";
    }

    j["steps"].push_back({{"row", step.position.row},
                          {"col", step.position.col},
                          {"type", typeStr},
                          {"timestamp", step.timestamp}});
  }

  return j.dump();
}

} // namespace api
