#ifndef STATE_H
#define STATE_H

#include <string>
#include "ClientSession.h"

/**
 * Паттерн State (Состояние)
 * Абстрактный базовый класс для состояний сессии клиента.
 */
class State {
public:
    virtual ~State() {}
    /**
     * Обработка запроса в зависимости от текущего состояния.
     */
    virtual void handleRequest(ClientSession& session, const std::string& request) = 0;
    virtual std::string getName() = 0;
};

/**
 * Обычное состояние: команды исполняются немедленно.
 */
class NormalState : public State {
public:
    void handleRequest(ClientSession& session, const std::string& request) override;
    std::string getName() override { return "Normal"; }
};

/**
 * Состояние транзакции: команды модификации ставятся в очередь.
 */
class TransactionState : public State {
public:
    void handleRequest(ClientSession& session, const std::string& request) override;
    std::string getName() override { return "Transaction"; }
};

#endif
