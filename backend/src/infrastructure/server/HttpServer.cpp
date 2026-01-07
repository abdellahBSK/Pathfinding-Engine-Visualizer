#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#endif

#include "infrastructure/server/HttpServer.h"
#include <iostream>
#include <sstream>
#include <thread>
#include <string>
#include <algorithm>

namespace infrastructure {

HttpServer::HttpServer(int port) : port_(port), server_socket_(nullptr) {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
}

HttpServer::~HttpServer() {
    if (server_socket_) {
#ifdef _WIN32
        closesocket(reinterpret_cast<SOCKET>(server_socket_));
        WSACleanup();
#else
        close(reinterpret_cast<int>(reinterpret_cast<intptr_t>(server_socket_)));
#endif
    }
}

void HttpServer::setHandler(RequestHandler handler) {
    handler_ = handler;
}

void HttpServer::start() {
#ifdef _WIN32
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Failed to create socket" << std::endl;
        return;
    }
    
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));
    
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port_);
    
    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed" << std::endl;
        closesocket(serverSocket);
        return;
    }
    
    if (listen(serverSocket, 10) == SOCKET_ERROR) {
        std::cerr << "Listen failed" << std::endl;
        closesocket(serverSocket);
        return;
    }
    
    server_socket_ = reinterpret_cast<void*>(serverSocket);
#else
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return;
    }
    
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port_);
    
    if (bind(serverSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) < 0) {
        std::cerr << "Bind failed" << std::endl;
        close(serverSocket);
        return;
    }
    
    if (listen(serverSocket, 10) < 0) {
        std::cerr << "Listen failed" << std::endl;
        close(serverSocket);
        return;
    }
    
    server_socket_ = reinterpret_cast<void*>(reinterpret_cast<intptr_t>(serverSocket));
#endif

    std::cout << "Server listening on port " << port_ << std::endl;

    while (true) {
#ifdef _WIN32
        SOCKET clientSocket = accept(reinterpret_cast<SOCKET>(server_socket_), nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) {
            continue;
        }
        std::thread(&HttpServer::handleRequest, this, clientSocket).detach();
#else
        int clientSocket = accept(reinterpret_cast<int>(reinterpret_cast<intptr_t>(server_socket_)), nullptr, nullptr);
        if (clientSocket < 0) {
            continue;
        }
        std::thread(&HttpServer::handleRequest, this, clientSocket).detach();
#endif
    }
}

void HttpServer::handleRequest(int clientSocket) {
    std::string request = readRequest(clientSocket);
    
    if (request.empty()) {
        sendResponse(clientSocket, "Bad Request", 400);
        return;
    }
    
    // Parse method and path
    std::istringstream iss(request);
    std::string method, path, version;
    iss >> method >> path >> version;
    
    // Extract body (if POST)
    std::string body;
    size_t bodyPos = request.find("\r\n\r\n");
    if (bodyPos != std::string::npos) {
        body = request.substr(bodyPos + 4);
    }
    
    if (handler_) {
        std::string responseBody = handler_(method, path, body);
        sendResponse(clientSocket, responseBody, 200);
    } else {
        sendResponse(clientSocket, "No handler set", 500);
    }
    
#ifdef _WIN32
    closesocket(clientSocket);
#else
    close(clientSocket);
#endif
}

std::string HttpServer::readRequest(int clientSocket) {
    std::string request;
    char buffer[4096] = {0};
    
#ifdef _WIN32
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        request = buffer;
    }
#else
    ssize_t bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        request = buffer;
    }
#endif
    
    return request;
}

void HttpServer::sendResponse(int clientSocket, const std::string& response, int statusCode) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << statusCode << " OK\r\n";
    oss << "Content-Type: application/json\r\n";
    oss << "Access-Control-Allow-Origin: *\r\n";
    oss << "Access-Control-Allow-Methods: POST, OPTIONS\r\n";
    oss << "Access-Control-Allow-Headers: Content-Type\r\n";
    oss << "Content-Length: " << response.length() << "\r\n";
    oss << "\r\n";
    oss << response;
    
    std::string fullResponse = oss.str();
    
#ifdef _WIN32
    send(clientSocket, fullResponse.c_str(), static_cast<int>(fullResponse.length()), 0);
#else
    send(clientSocket, fullResponse.c_str(), fullResponse.length(), 0);
#endif
}

} // namespace infrastructure

