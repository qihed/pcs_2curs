#include "Server.h"
#include <iostream>

int main() {
    try {
        Server server(6379); // Using Redis-like default port
        server.start();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
