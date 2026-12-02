/**
 * @file Logger.h
 * @brief Простой потокобезопасный логгер с временными метками.
 *
 * Запись производится в файл в режиме дозаписи (append) с обязательным
 * flush после каждой строки. Формат строки:
 * @code
 * YYYY-MM-DD HH:MM:SS [INFO|CRIT] <message>
 * @endcode
 */
#pragma once
#include <string>
#include <fstream>

/**
 * @brief Логгер сообщений с меткой времени и уровнем важности.
 */
class Logger {
public:
    /**
     * @brief Открывает лог-файл.
     * @param path Путь к лог-файлу.
     * @throws InterfaceError если файл не удалось открыть.
     */
    explicit Logger(const std::string& path);

    ~Logger();

    /**
     * @brief Записывает сообщение в лог.
     * @param message Текст сообщения.
     * @param isCritical true — метка CRIT, false — метка INFO.
     *
     * Если файл не откры, запись молча игнорируется.
     */
    void writeLog(const std::string& message, bool isCritical);

private:
    /**
     * @brief Формирует текущую метку времени.
     * @return Строка вида `YYYY-MM-DD HH:MM:SS`.
     */
    std::string formatTimestamp() const;

    std::ofstream file_; ///< Выходной поток лог-файла.
};
