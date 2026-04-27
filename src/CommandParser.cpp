#include "CommandParser.h"
#include <algorithm>

Command* ConcreteCommandParser::parse(const std::string& raw) {
    std::stringstream ss(raw);
    std::string cmd;
    ss >> cmd;
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

    if (cmd == "GET") {
        std::string key;
        if (ss >> key) return new GetCommand(key);
        return new UnknownCommand("GET requires 1 argument");
    } else if (cmd == "SET") {
        std::string key, value;
        if (ss >> key >> value) return new SetCommand(key, value);
        return new UnknownCommand("SET requires 2 arguments");
    } else if (cmd == "DEL") {
        std::string key;
        if (ss >> key) return new DelCommand(key);
        return new UnknownCommand("DEL requires 1 argument");
    } else if (cmd == "BEGIN") {
        return new BeginCommand();
    } else if (cmd == "COMMIT") {
        return new CommitCommand();
    } else if (cmd == "ROLLBACK") {
        return new RollbackCommand();
    }
    
    if (cmd.empty()) return new UnknownCommand("Empty command");
    return new UnknownCommand("Unknown command: " + cmd);
}
