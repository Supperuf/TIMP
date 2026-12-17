/** @file modAlphaCipher.h
 * @brief Интерфейс шифра с циклическими сдвигами русского алфавита.
 * @version 1.0
 * @warning Учебный алгоритм, не предназначен для защиты данных.
 */
#pragma once
#include "cipher_error.h"
#include <string>
#include <vector>

/** @brief Шифр Гронсфельда в учебном варианте с буквенным ключом.
 * @details Использует 33 буквы русского алфавита; А = 0, Ё = 6, Я = 32.
 */
class modAlphaCipher {
public:
    /** @brief Создаёт шифратор и устанавливает ключ.
     * @param key Буквы русского алфавита.
     * @throw cipher_error Пустой, недопустимый или слабый ключ.
     */
    explicit modAlphaCipher(const std::wstring& key);

    /** @brief Шифрует открытый текст.
     * @param text Исходная строка; нерусские символы пропускаются.
     * @return Шифротекст из прописных русских букв.
     * @throw cipher_error После нормализации не осталось букв.
     */
    std::wstring encrypt(const std::wstring& text) const;

    /** @brief Восстанавливает нормализованный исходный текст.
     * @param text Непустой шифротекст из прописных русских букв.
     * @return Расшифрованная строка.
     * @throw cipher_error Пустой или недопустимый шифротекст.
     */
    std::wstring decrypt(const std::wstring& text) const;

private:
    static const std::wstring alphabet; ///< Русский алфавит с Ё.
    std::vector<std::size_t> shifts; ///< Номера букв ключа.
    /** @brief Переводит строчную русскую букву в прописную. */
    static wchar_t upper(wchar_t symbol);
};
