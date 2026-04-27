#ifndef TRANSACTION_CONTEXT_H
#define TRANSACTION_CONTEXT_H

#include <string>
#include <map>

struct TransactionContext {
    std::map<std::string, std::string> changes;
    std::map<std::string, bool> deleted;
    bool active = false;

    void clear() {
        changes.clear();
        deleted.clear();
        active = false;
    }
};

#endif
