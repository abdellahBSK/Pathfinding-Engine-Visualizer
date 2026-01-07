#pragma once

#include <string>
#include <functional>

namespace infrastructure {

/**
 * Simple HTTP server interface
 */
class HttpServer {
public:
    using RequestHandler = std::function<std::string(const std::string& method, const std::string& path, const std::string& body)>;
    
    HttpServer(int port);
    ~HttpServer();
    
    /**
     * Start the server
     */
    void start();
    
    /**
     * Set handler for requests
     */
    void setHandler(RequestHandler handler);

private:
    int port_;
    RequestHandler handler_;
    void* server_socket_;  // Platform-dependent socket
    
    void handleRequest(int clientSocket);
    std::string readRequest(int clientSocket);
    void sendResponse(int clientSocket, const std::string& response, int statusCode = 200);
};

} // namespace infrastructure

