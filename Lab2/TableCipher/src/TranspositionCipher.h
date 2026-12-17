/** @file TranspositionCipher.h
 * @brief Интерфейс табличной маршрутной перестановки.
 * @version 1.0
 */
#pragma once
#include "cipher_error.h"
#include <string>

/** @brief Перестановка по прямоугольной таблице без дополнения.
 * @details Запись слева направо по строкам, чтение сверху вниз
 * по столбцам справа налево. Пустые ячейки пропускаются.
 */
class TranspositionCipher {
public:
    /** @brief Устанавливает количество столбцов.
     * @param key Целое число от 2 до 10000.
     * @throw cipher_error Ключ вне допустимого диапазона.
     */
    explicit TranspositionCipher(int key);

    /** @brief Выполняет чтение таблицы по заданному маршруту.
     * @param text Открытый текст, длина больше числа столбцов.
     * @return Переставленный текст исходной длины.
     * @throw cipher_error Пустой, непечатный или слишком короткий текст.
     */
    std::wstring encrypt(const std::wstring& text) const;

    /** @brief Восстанавливает исходное расположение символов.
     * @param text Шифротекст, длина больше числа столбцов.
     * @return Исходная строка со всеми пробелами и знаками.
     * @throw cipher_error Пустой, непечатный или слишком короткий текст.
     */
    std::wstring decrypt(const std::wstring& text) const;

private:
    std::size_t cols; ///< Количество столбцов.
    /** @brief Проверяет допустимость сообщения.
     * @param text Проверяемая строка.
     * @throw cipher_error Нарушено ограничение на текст.
     */
    void validate(const std::wstring& text) const;
};
