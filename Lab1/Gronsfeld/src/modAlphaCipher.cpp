/** @file modAlphaCipher.cpp
 * @brief Реализация циклических сдвигов.
 */
#include "modAlphaCipher.h"
#include <stdexcept>

const std::wstring modAlphaCipher::alphabet =
    L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

wchar_t modAlphaCipher::upper(wchar_t symbol) {
    if (symbol == L'ё') return L'Ё';
    if (symbol >= L'а' && symbol <= L'я')
        return symbol - L'а' + L'А';
    return symbol;
}

modAlphaCipher::modAlphaCipher(const std::wstring& key) {
    if (key.empty()) throw std::invalid_argument("Empty key");
    for (wchar_t letter : key) {
        auto number = alphabet.find(upper(letter));
        if (number == std::wstring::npos)
            throw std::invalid_argument("Invalid key");
        shifts.push_back(number);
    }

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
    if (result.empty()) throw std::invalid_argument("Empty open text");
    return result;
}

std::wstring modAlphaCipher::decrypt(const std::wstring& text) const {
    if (text.empty()) throw std::invalid_argument("Empty cipher text");
    std::wstring result;
    result.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        const auto n = alphabet.find(text[i]);
        if (n == std::wstring::npos)
            throw std::invalid_argument("Invalid cipher text");
        result += alphabet[(n + alphabet.size()
                            - shifts[i % shifts.size()]) % alphabet.size()];
    }
    return result;
}
