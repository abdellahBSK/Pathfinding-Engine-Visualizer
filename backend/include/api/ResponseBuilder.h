#pragma once

#include <string>
#include "application/PathfindingService.h"

namespace api {

/**
 * Build JSON response from pathfinding result
 */
class ResponseBuilder {
public:
    /**
     * Build JSON string from response
     */
    static std::string build(const application::PathfindingService::SolveResponse& response);
};

} // namespace api

