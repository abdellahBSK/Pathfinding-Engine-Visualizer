#include <iostream>
#include "infrastructure/server/HttpServer.h"
#include "api/RequestParser.h"
#include "api/ResponseBuilder.h"
#include "application/PathfindingService.h"

int main() {
    std::cout << "Pathfinding backend server starting..." << std::endl;
    
    infrastructure::HttpServer server(8080);
    
    application::PathfindingService service;
    
    server.setHandler([&service](const std::string& method, const std::string& path, const std::string& body) -> std::string {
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
            
            auto response = service.solve(request);
            
            return api::ResponseBuilder::build(response);
        }
        
        // Handle 404
        return "{\"error\": \"Not found\"}";
    });
    
    server.start();
    
    return 0;
}
