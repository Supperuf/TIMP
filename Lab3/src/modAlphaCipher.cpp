/** @file modAlphaCipher.cpp
 * @brief Реализация циклических сдвигов.
 */
#include "modAlphaCipher.h"
#include "cipher_error.h"
#include <algorithm>

const std::wstring modAlphaCipher::alphabet =
    L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

wchar_t modAlphaCipher::upper(wchar_t symbol) {
    if (symbol == L'ё') return L'Ё';
    if (symbol >= L'а' && symbol <= L'я')
        return symbol - L'а' + L'А';
    return symbol;
}

modAlphaCipher::modAlphaCipher(const std::wstring& key) {
    if (key.empty()) throw cipher_error("Empty key");
    for (wchar_t letter : key) {
        auto number = alphabet.find(upper(letter));
        if (number == std::wstring::npos)
            throw cipher_error("Invalid key");
        shifts.push_back(number);
    }
    const auto zeros = static_cast<std::size_t>(
        std::count(shifts.begin(), shifts.end(), 0));
    if (zeros > shifts.size() / 2)
        throw cipher_error("Weak key");
}

std::wstring modAlphaCipher::encrypt(const std::wstring& text) const {
    std::wstring result;
    result.reserve(text.size());
    for (wchar_t letter : text) {
        const auto n = alphabet.find(upper(letter));
        if (n == std::wstring::npos) continue;
        const auto shift = shifts[result.size() % shifts.size()];
        result += alphabet[(n + shift) % alphabet.size()];
    }
    if (result.empty()) throw cipher_error("Empty open text");
    return result;
}

std::wstring modAlphaCipher::decrypt(const std::wstring& text) const {
    if (text.empty()) throw cipher_error("Empty cipher text");
    std::wstring result;
    result.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        const auto n = alphabet.find(text[i]);
        if (n == std::wstring::npos)
            throw cipher_error("Invalid cipher text");
        result += alphabet[(n + alphabet.size()
                            - shifts[i % shifts.size()]) % alphabet.size()];
    }
    return result;
}
