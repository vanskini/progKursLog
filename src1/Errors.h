/**
 * @file Errors.h
 * @brief Иерархия исключений программы vcalc.
 *
 * Все исключения наследуются от ProgramError, который в свою очередь
 * является наследником std::runtime_error. Это позволяет ловить
 * ошибки как по конкретному типу, так и по общему базовому классу.
 */
#pragma once
#include <stdexcept>
#include <string>

/**
 * @brief Базовый класс для всех исключений программы.
 */
class ProgramError : public std::runtime_error {
public:
    /**
     * @param msg Текстовое описание ошибки.
     */
    explicit ProgramError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Ошибка разбора аргументов командной строки или конфигурации.
 */
class InterfaceError : public ProgramError {
public:
    explicit InterfaceError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Ошибка работы с файлом базы аутентификации.
 */
class BaseError : public ProgramError {
public:
    explicit BaseError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Ошибка криптографических операций (хэширование, разбор auth-сообщения).
 */
class CryptoError : public ProgramError {
public:
    explicit CryptoError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Ошибка сетевого взаимодействия (socket/bind/listen/recv/send).
 */
class NetworkError : public ProgramError {
public:
    explicit NetworkError(const std::string& msg) : ProgramError(msg) {}
};

/**
 * @brief Служебное исключение (в текущей реализации не используется).
 */
class NoCritError : public ProgramError {
public:
    explicit NoCritError(const std::string& msg) : ProgramError(msg) {}
};
