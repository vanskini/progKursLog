/**
 * @file Communicator.h
 * @brief TCP-сервер: аутентификация клиентов и обработка запросов.
 *
 * Протокол:
 *  1. Клиент отправляет auth-сообщение:
 *     `login + salt_hex(16) + hash_hex(64)`,
 *     где hash = SHA256(salt + password) в hex.
 *  2. Сервер отвечает строкой `OK` либо `ERR`.
 *  3. После успешной аутентификации клиент отправляет:
 *     - uint32 N — число запросов;
 *     - для каждого запроса: uint32 S и S float-значений.
 *  4. Сервер на каждый запрос возвращает float — сумму квадратов.
 *
 * Все целые и float передаются в сетевом порядке байтов.
 */
#pragma once
#include <string>
#include <cstdint>
#include <tuple>
#include <vector>
#include "Base.h"
#include "Logger.h"
#include "Calc.h"

/**
 * @brief TCP-сервер аутентификации и вычислений.
 */
class Communicator {
public:
    /**
     * @param port   TCP-порт прослушивания.
     * @param base   Ссылка на базу учётных данных (время жизни ≥ Communicator).
     * @param logger Ссылка на логгер.
     * @param calc   Ссылка на вычислитель.
     */
    Communicator(uint16_t port, Base& base, Logger& logger, Calc& calc);
    ~Communicator();

    /**
     * @brief Создаёт сокет, настраивает SO_REUSEADDR, выполняет bind/listen.
     * @throws NetworkError при ошибке любого системного вызова.
     */
    void start();

    /**
     * @brief Бесконечный цикл accept() с обработкой каждого клиента.
     *
     * Исключения внутри serveClient логируются и не прерывают цикл.
     */
    void run();

    /**
     * @brief Возвращает SHA-256 от строки в hex-представлении (нижний регистр).
     */
    std::string sha256Hex(const std::string& input) const;

    /**
     * @brief Разбирает auth-сообщение на компоненты.
     * @param msg Сообщение длиной не менее 80 символов.
     * @return Кортеж (login, salt_hex, hash_hex).
     * @throws CryptoError если сообщение короче ожидаемого или логин пуст.
     */
    std::tuple<std::string, std::string, std::string>
        parseAuthMessage(const std::string& msg) const;

    /**
     * @brief Проверяет соответствие hash = SHA256(salt + password).
     * @param login Логин.
     * @param salt  Соль (hex).
     * @param hash  Ожидаемый хэш (hex).
     * @return true при совпадении.
     * @throws BaseError если логин отсутствует в базе.
     *
     * Сравнение выполняется в постоянном времени (VerifyBufsEqual).
     */
    bool verifyHash(const std::string& login,
                    const std::string& salt,
                    const std::string& hash) const;

private:
    /**
     * @brief Обслуживает одного клиента: аутентификация и цикл запросов.
     */
    void serveClient(int clientFd, const std::string& peer);

    /**
     * @brief Выполняет аутентификацию клиента с таймаутом 5 секунд.
     * @param fd       Дескриптор сокета.
     * @param outLogin При успехе заполняется логином.
     * @return true при успешной аутентификации.
     * @throws NetworkError при разрыве соединения или ошибке recv/send.
     */
    bool authenticate(int fd, std::string& outLogin);

    /**
     * @brief Читает ровно @p n байт из сокета.
     * @throws NetworkError при закрытии соединения или ошибке recv.
     */
    void recvExact(int fd, void* buf, size_t n);

    /**
     * @brief Записывает ровно @p n байт в сокет.
     * @throws NetworkError при ошибке send.
     */
    void sendExact(int fd, const void* buf, size_t n);

    /**
     * @brief Отправляет строку, добавляя '\n'.
     */
    void sendLine(int fd, const std::string& s);

    int      listenFd_ = -1; ///< Слушающий сокет (-1 до start()).
    uint16_t port_;          ///< Порт прослушивания.
    Base&    base_;          ///< База учётных данных.
    Logger&  logger_;        ///< Логгер.
    Calc&    calc_;          ///< Вычислитель.
};
