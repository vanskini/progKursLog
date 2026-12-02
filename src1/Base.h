/**
 * @file Base.h
 * @brief Загрузка и поиск учётных данных в текстовой базе.
 *
 * Формат базы — одна запись на строку: `login:password`. Пустые строки
 * игнорируются. Строки без ':' или с ':' в позиции 0 считаются ошибкой.
 */
#pragma once
#include <string>
#include <map>

/**
 * @brief Текстовая база «логин:пароль».
 */
class Base {
public:
    /**
     * @brief Загружает базу из файла.
     * @param path Путь к файлу.
     * @throws BaseError если файл не удалось открыть или строка
     *         имеет неверный формат.
     *
     * Перед загрузкой содержимое базы очищается.
     */
    void load(const std::string& path);

    /**
     * @brief Проверяет наличие логина в базе.
     */
    bool findLogin(const std::string& login) const;

    /**
     * @brief Возвращает пароль по логину.
     * @throws BaseError если логин не найден.
     */
    std::string getPassword(const std::string& login) const;

private:
    std::map<std::string, std::string> data_; ///< Логин : пароль.
};
