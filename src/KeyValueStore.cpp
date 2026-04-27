#include "KeyValueStore.h"

// Инициализация статического поля
KeyValueStore* KeyValueStore::instance = nullptr;

/**
 * Реализация Singleton: ленивая инициализация экземпляра
 */
KeyValueStore* KeyValueStore::getInstance() {
    if (instance == nullptr) {
        instance = new KeyValueStore();
    }
    return instance;
}

/**
 * Установка значения (потокобезопасно)
 */
void KeyValueStore::set(const std::string& key, const std::string& value) {
    std::lock_guard<std::mutex> lock(mtx);
    data[key] = value;
}

/**
 * Получение значения
 */
std::string KeyValueStore::get(const std::string& key) {
    std::lock_guard<std::mutex> lock(mtx);
    if (data.count(key)) {
        return data[key];
    }
    return "(nil)"; // Стандартный ответ Redis при отсутствии ключа
}

/**
 * Удаление значения
 */
void KeyValueStore::del(const std::string& key) {
    std::lock_guard<std::mutex> lock(mtx);
    data.erase(key);
}

/**
 * Применение накопленных изменений из транзакции
 */
void KeyValueStore::applyChanges(const std::map<std::string, std::string>& changes, const std::map<std::string, bool>& deleted) {
    std::lock_guard<std::mutex> lock(mtx);
    // Сначала удаляем ключи, помеченные на удаление
    for (const auto& pair : deleted) {
        if (pair.second) {
            data.erase(pair.first);
        }
    }
    // Затем добавляем новые или обновленные значения
    for (const auto& pair : changes) {
        data[pair.first] = pair.second;
    }
}
