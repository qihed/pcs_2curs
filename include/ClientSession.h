#ifndef CLIENT_SESSION_H
#define CLIENT_SESSION_H

#include <string>
#include "TransactionContext.h"

class State;

class ClientSession {
private:
    State* state;
    TransactionContext context;
    int clientSocket;

public:
    ClientSession(int socket);
    ~ClientSession();

    void handleRequest(const std::string& request);
    void setState(State* newState);
    void sendResponse(const std::string& response);
    
    TransactionContext& getContext() { return context; }
    int getSocket() const { return clientSocket; }
};

#endif
