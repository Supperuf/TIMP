/** @file TranspositionCipher.cpp
 * @brief Реализация табличной маршрутной перестановки.
 */
#include "TranspositionCipher.h"
#include <stdexcept>

TranspositionCipher::TranspositionCipher(int key) {
    if (key <= 0)
        throw std::invalid_argument("Invalid key: expected positive integer");
    cols = static_cast<std::size_t>(key);
}

std::wstring TranspositionCipher::encrypt(const std::wstring& text) const {
    std::wstring result;
    result.reserve(text.size());
    for (std::size_t col = (cols < text.size() ? cols : text.size()); col > 0; --col)
        for (std::size_t pos = col - 1; pos < text.size(); pos += cols)
            result += text[pos];
    return result;
}

std::wstring TranspositionCipher::decrypt(const std::wstring& text) const {
    std::wstring result(text.size(), L' ');
    std::size_t offset = 0;
    for (std::size_t col = (cols < text.size() ? cols : text.size()); col > 0; --col)
        for (std::size_t pos = col - 1; pos < text.size(); pos += cols)
            result[pos] = text[offset++];
    return result;
}
