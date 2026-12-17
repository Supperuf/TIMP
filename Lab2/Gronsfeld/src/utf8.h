/** @file utf8.h
 * @brief Преобразование между UTF-8 и широкими строками (C++17).
 */
#pragma once
#include <codecvt>
#include <locale>
#include <string>

/** @brief Преобразует UTF-8 в std::wstring. */
inline std::wstring from_utf8(const std::string& text) {
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.from_bytes(text);
}
/** @brief Преобразует std::wstring в UTF-8. */
inline std::string to_utf8(const std::wstring& text) {
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.to_bytes(text);
}
