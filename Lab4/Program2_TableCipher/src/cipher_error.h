/** @file cipher_error.h
 * @brief Исключение при недопустимых входных данных.
 */
#pragma once
#include <stdexcept>

/** @brief Ошибка шифрования или расшифрования.
 * @details Наследует std::invalid_argument и сохраняет сообщение what().
 */
class cipher_error : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};
