#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>
#include "KeyValueStore.h"
#include "TransactionContext.h"

/**
 * Паттерн Command (Команда)
 * Базовый абстрактный класс для всех команд сервера.
 */
class Command {
public:
    virtual ~Command() {}
    /**
     * Выполнение команды.
     * @param store Ссылка на основное хранилище (Singleton)
     * @param context Ссылка на контекст транзакции конкретного клиента
     * @return Ответ для отправки клиенту
     */
    virtual std::string execute(KeyValueStore& store, TransactionContext& context) = 0;
};

// Конкретная реализация: Получение значения
class GetCommand : public Command {
    std::string key;
public:
    GetCommand(const std::string& k) : key(k) {}
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

// Конкретная реализация: Установка значения
class SetCommand : public Command {
    std::string key, value;
public:
    SetCommand(const std::string& k, const std::string& v) : key(k), value(v) {}
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

// Конкретная реализация: Удаление ключа
class DelCommand : public Command {
    std::string key;
public:
    DelCommand(const std::string& k) : key(k) {}
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

// Команды управления транзакциями
class BeginCommand : public Command {
public:
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

class CommitCommand : public Command {
public:
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

class RollbackCommand : public Command {
public:
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

// Обработка неизвестных команд
class UnknownCommand : public Command {
    std::string msg;
public:
    UnknownCommand(const std::string& m = "Unknown command") : msg(m) {}
    std::string execute(KeyValueStore& store, TransactionContext& context) override;
};

#endif
