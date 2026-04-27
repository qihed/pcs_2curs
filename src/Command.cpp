#include "Command.h"

/**
 * Логика GET: если идет транзакция, сначала проверяем временные изменения.
 */
std::string GetCommand::execute(KeyValueStore& store, TransactionContext& context) {
    if (context.active) {
        if (context.deleted.count(key) && context.deleted[key]) return "(nil)";
        if (context.changes.count(key)) return context.changes[key];
    }
    return store.get(key);
}

/**
 * Логика SET: если транзакция активна, пишем в буфер, иначе — сразу в базу.
 */
std::string SetCommand::execute(KeyValueStore& store, TransactionContext& context) {
    if (context.active) {
        context.changes[key] = value;
        context.deleted[key] = false;
        return "QUEUED";
    }
    store.set(key, value);
    return "OK";
}

/**
 * Логика DEL: помечаем на удаление в буфере или удаляем из базы.
 */
std::string DelCommand::execute(KeyValueStore& store, TransactionContext& context) {
    if (context.active) {
        context.deleted[key] = true;
        context.changes.erase(key);
        return "QUEUED";
    }
    store.del(key);
    return "OK";
}

/**
 * Начало транзакции: активируем флаг в контексте.
 */
std::string BeginCommand::execute(KeyValueStore& store, TransactionContext& context) {
    if (context.active) return "ERR: Transaction already active";
    context.active = true;
    return "OK";
}

/**
 * Фиксация: переносим данные из контекста в Singleton хранилище.
 */
std::string CommitCommand::execute(KeyValueStore& store, TransactionContext& context) {
    if (!context.active) return "ERR: No active transaction";
    store.applyChanges(context.changes, context.deleted);
    context.clear();
    return "OK";
}

/**
 * Откат: просто очищаем временный буфер.
 */
std::string RollbackCommand::execute(KeyValueStore& store, TransactionContext& context) {
    if (!context.active) return "ERR: No active transaction";
    context.clear();
    return "OK";
}

std::string UnknownCommand::execute(KeyValueStore& store, TransactionContext& context) {
    return "ERR: " + msg;
}
