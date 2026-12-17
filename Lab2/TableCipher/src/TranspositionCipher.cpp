/** @file TranspositionCipher.cpp
 * @brief Реализация табличной маршрутной перестановки.
 */
#include "TranspositionCipher.h"
#include "cipher_error.h"

TranspositionCipher::TranspositionCipher(int key) {
    if (key < 2 || key > 10000)
        throw cipher_error("Invalid key: expected 2..10000");
    cols = static_cast<std::size_t>(key);
}

void TranspositionCipher::validate(const std::wstring& text) const {
    if (text.empty()) throw cipher_error("Empty text");
    if (text.size() <= cols) throw cipher_error("Text too short for key");
    for (wchar_t ch : text) {
        // Управляющие знаки Unicode C0, DEL и C1 недопустимы.
        if (ch < 32 || (ch >= 127 && ch <= 159))
            throw cipher_error("Non-printable character");
    }
}

std::wstring TranspositionCipher::encrypt(const std::wstring& text) const {
    validate(text);
    std::wstring result;
    result.reserve(text.size());
    for (std::size_t col = cols; col > 0; --col)
        for (std::size_t pos = col - 1; pos < text.size(); pos += cols)
            result += text[pos];
    return result;
}

std::wstring TranspositionCipher::decrypt(const std::wstring& text) const {
    validate(text);
    std::wstring result(text.size(), L' ');
    std::size_t offset = 0;
    for (std::size_t col = cols; col > 0; --col)
        for (std::size_t pos = col - 1; pos < text.size(); pos += cols)
            result[pos] = text[offset++];
    return result;
}
