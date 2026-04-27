#ifndef SERVER_H
#define SERVER_H

#include <vector>
#include <thread>

class Server {
private:
    int serverSocket;
    int port;
    bool running;

public:
    Server(int port);
    void start();
    void stop();
};

#endif
