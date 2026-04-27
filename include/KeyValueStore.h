#ifndef KEY_VALUE_STORE_H
#define KEY_VALUE_STORE_H

#include <string>
#include <map>
#include <mutex>

/**
 * Паттерн Singleton (Одиночка)
 * Класс хранилища данных, доступный в единственном экземпляре.
 * Обеспечивает потокобезопасный доступ к данным через mutex.
 */
class KeyValueStore {
private:
    std::map<std::string, std::string> data; // Основное хранилище данных
    std::mutex mtx;                          // Мьютекс для защиты от гонок данных
    static KeyValueStore* instance;          // Указатель на единственный экземпляр
    
    // Приватный конструктор для предотвращения создания объектов извне
    KeyValueStore() {}

public:
    // Глобальная точка доступа к экземпляру
    static KeyValueStore* getInstance();
    
    // Базовые операции
    void set(const std::string& key, const std::string& value);
    std::string get(const std::string& key);
    void del(const std::string& key);
    
    // Метод для массового применения изменений (используется при COMMIT транзакции)
    void applyChanges(const std::map<std::string, std::string>& changes, const std::map<std::string, bool>& deleted);
};

#endif
