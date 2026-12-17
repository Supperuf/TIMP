/** @file TranspositionCipher.h
 * @brief Интерфейс табличной маршрутной перестановки.
 * @version 1.0
 */
#pragma once
#include <string>

/** @brief Перестановка по прямоугольной таблице без дополнения.
 * @details Запись слева направо по строкам, чтение сверху вниз
 * по столбцам справа налево. Пустые ячейки пропускаются.
 */
class TranspositionCipher {
public:
    /** @brief Устанавливает количество столбцов.
     * @param key Положительное целое число.
     * @throw std::invalid_argument Ключ вне допустимого диапазона.
     */
    explicit TranspositionCipher(int key);

    /** @brief Выполняет чтение таблицы по заданному маршруту.
     * @param text Открытый текст.
     * @return Переставленный текст исходной длины.
     * @throw std::invalid_argument Недопустимый текст.
     */
    std::wstring encrypt(const std::wstring& text) const;

    /** @brief Восстанавливает исходное расположение символов.
     * @param text Шифротекст.
     * @return Исходная строка со всеми пробелами и знаками.
     * @throw std::invalid_argument Недопустимый текст.
     */
    std::wstring decrypt(const std::wstring& text) const;

private:
    std::size_t cols; ///< Количество столбцов.
};
