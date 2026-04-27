#include "State.h"
#include "CommandParser.h"
#include <memory>

/**
 * Обработка в нормальном состоянии.
 * Если после команды контекст стал активным, переключаемся в состояние транзакции.
 */
void NormalState::handleRequest(ClientSession& session, const std::string& request) {
    ConcreteCommandParser parser;
    std::unique_ptr<Command> cmd(parser.parse(request));
    
    std::string response = cmd->execute(*KeyValueStore::getInstance(), session.getContext());
    session.sendResponse(response);

    // Переход в состояние транзакции, если пользователь ввел BEGIN
    if (session.getContext().active) {
        session.setState(new TransactionState());
    }
}

/**
 * Обработка в состоянии транзакции.
 * Если после команды контекст перестал быть активным (COMMIT/ROLLBACK), возвращаемся в нормальное состояние.
 */
void TransactionState::handleRequest(ClientSession& session, const std::string& request) {
    ConcreteCommandParser parser;
    std::unique_ptr<Command> cmd(parser.parse(request));
    
    std::string response = cmd->execute(*KeyValueStore::getInstance(), session.getContext());
    session.sendResponse(response);

    // Возврат в обычное состояние после завершения транзакции
    if (!session.getContext().active) {
        session.setState(new NormalState());
    }
}
