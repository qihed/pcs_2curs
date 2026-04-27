#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <string>
#include <vector>
#include <sstream>
#include "Command.h"

/**
 * Паттерн Factory Method (Фабричный метод)
 * Интерфейс для создания объектов команд на основе текста запроса.
 */
class CommandParser {
public:
    virtual ~CommandParser() {}
    // Фабричный метод
    virtual Command* parse(const std::string& raw) = 0;
};

/**
 * Конкретная реализация фабрики.
 * Разбирает строку (например, "SET k v") и возвращает соответствующий объект.
 */
class ConcreteCommandParser : public CommandParser {
public:
    Command* parse(const std::string& raw) override;
};

#endif
