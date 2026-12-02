/**
 * @file Interface.h
 * @brief Разбор аргументов командной строки и хранение параметров запуска.
 */
#pragma once
#include <string>
#include <cstdint>

/**
 * @brief Параметры запуска сервера.
 */
struct Params {
    std::string baseFile = "/etc/vcalc.conf"; ///< Путь к файлу базы логинов/паролей.
    std::string logFile  = "/var/log/vcalc.log"; ///< Путь к лог-файлу.
    uint16_t    port     = 33333; ///< TCP-порт прослушивания (1..65535).
};

/**
 * @brief Интерфейс разбора командной строки.
 *
 * Поддерживает опции:
 *  - `-h`, `--help`        — показать справку;
 *  - `-b`, `--base <path>` — путь к базе аутентификации;
 *  - `-l`, `--log <path>`  — путь к лог-файлу;
 *  - `-p`, `--port <n>`    — TCP-порт (1..65535).
 */
class Interface {
public:
    Interface() = default;

    /**
     * @brief Разбирает аргументы командной строки и заполняет params_.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов (argv[0] — имя программы).
     * @return true, если аргументы корректны и можно запускать сервер;
     *         false, если запрошена справка или аргументы отсутствуют.
     * @throws InterfaceError при некорректном значении опции или
     *         неизвестной опции.
     */
    bool parseArguments(int argc, char** argv);

    /**
     * @brief Возвращает текст справки по использованию программы.
     */
    std::string displayHelp() const;

    /**
     * @brief Возвращает разобранные параметры запуска.
     */
    const Params& getParams() const { return params_; }

private:
    Params params_; ///< Хранилище разобранных параметров.
};
