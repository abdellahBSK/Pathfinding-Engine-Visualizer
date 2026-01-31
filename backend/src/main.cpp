#include "api/RequestParser.h"
#include "api/ResponseBuilder.h"
#include "application/PathfindingService.h"
#include "infrastructure/server/HttpServer.h"
#include <iostream>

int main() {
  std::cout << "Pathfinding backend server starting..." << std::endl;

  infrastructure::HttpServer server(8080);

  application::PathfindingService service;

  server.setHandler([&service](const std::string &method,
                               const std::string &path,
                               const std::string &body) -> std::string {
    // Handle CORS preflight
    if (method == "OPTIONS") {
      return "";
    }

    // Handle POST /solve
    if (method == "POST" && path == "/solve") {
      auto parsed = api::RequestParser::parse(body);

      if (!parsed.valid) {
        return "{\"error\": \"" + parsed.error + "\"}";
      }

      application::PathfindingService::SolveRequest request;
      request.grid = parsed.grid;
      request.algorithm = parsed.algorithm;

      std::cout << "  -> Algorithm: " << request.algorithm << std::endl;
      std::cout << "  -> Grid: " << request.grid->getCols() << "x"
                << request.grid->getRows() << std::endl;

      auto response = service.solve(request);

      std::cout << "  <- Found: " << (response.found ? "YES" : "NO")
                << std::endl;
      std::cout << "  <- Path Length: " << response.pathLength << std::endl;
      std::cout << "  <- Nodes Visited: " << response.nodesVisited << std::endl;
      std::cout << "  <- Time: " << response.executionTime << "ms" << std::endl;

      return api::ResponseBuilder::build(response);
    }

    // Handle 404
    return "{\"error\": \"Not found\"}";
  });

  server.start();

  return 0;
}
