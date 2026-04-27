#include "Server.h"
#include "ClientSession.h"
#include <iostream>
#include <vector>
#include <thread>

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define SOCKET int
#define INVALID_SOCKET -1
#endif

Server::Server(int port) : port(port), running(false) {}

void handleClient(int clientSocket) {
    ClientSession session(clientSocket);
    char buffer[1024];
    while (true) {
        int bytesReceived = recv(clientSocket, buffer, 1024, 0);
        if (bytesReceived <= 0) break;
        
        std::string request(buffer, bytesReceived);
        // Remove trailing \r \n
        request.erase(request.find_last_not_of(" \n\r\t")+1);
        
        if (request == "QUIT" || request == "EXIT") break;
        
        session.handleRequest(request);
    }
#ifdef _WIN32
    closesocket(clientSocket);
#else
    close(clientSocket);
#endif
}

void Server::start() {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);

    running = true;
    std::cout << "Server started on port " << port << std::endl;

    while (running) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket != -1) {
            std::cout << "New client connected" << std::endl;
            std::thread(handleClient, clientSocket).detach();
        }
    }
}

void Server::stop() {
    running = false;
#ifdef _WIN32
    closesocket(serverSocket);
    WSACleanup();
#else
    close(serverSocket);
#endif
}
