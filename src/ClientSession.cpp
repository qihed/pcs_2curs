#include "ClientSession.h"
#include "State.h"
#include <iostream>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <unistd.h>
#include <sys/socket.h>
#endif

ClientSession::ClientSession(int socket) : clientSocket(socket) {
    state = new NormalState();
}

ClientSession::~ClientSession() {
    delete state;
}

void ClientSession::setState(State* newState) {
    delete state;
    state = newState;
    std::cout << "Session changed state to: " << state->getName() << std::endl;
}

void ClientSession::handleRequest(const std::string& request) {
    state->handleRequest(*this, request);
}

void ClientSession::sendResponse(const std::string& response) {
    std::string fullResponse = response + "\n";
    send(clientSocket, fullResponse.c_str(), fullResponse.length(), 0);
}
