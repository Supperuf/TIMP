#pragma once
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cwctype>
/** @file ciphers.h
 * @brief Учебные модули шифрования.
 */
/** @brief Ошибка входных данных. */
class cipher_error : public std::invalid_argument {
public: using std::invalid_argument::invalid_argument;
};
/** @brief Шифр Гронсфельда для русского алфавита. */
class modAlphaCipher {
    const std::wstring alphabet = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    std::wstring key;
    wchar_t upper(wchar_t c) const {
        if(c==L'ё') return L'Ё';
        return c>=L'а' && c<=L'я' ? c-L'а'+L'А' : c;
    }
public:
    /** @brief Установка ключа.
     * @param k Русские буквы ключа.
     * @throw cipher_error Пустой, неверный или слабый ключ.
     */
    explicit modAlphaCipher(std::wstring k) {
        for(auto c:k) {
            c=upper(c);
            if(alphabet.find(c)==std::wstring::npos)
                throw cipher_error("Invalid key");
            key+=c;
        }
        if(key.empty()) throw cipher_error("Empty key");
        if(2*std::count(key.begin(),key.end(),L'А')>key.size())
            throw cipher_error("Weak key");
    }
    /** @brief Зашифрование с нормализацией текста.
     * @param s Открытый текст.
     * @return Шифротекст из прописных русских букв.
     * @throw cipher_error Нет русских букв.
     */
    std::wstring encrypt(const std::wstring& s) const {
        std::wstring r;
        for(auto c:s) {
            auto n=alphabet.find(upper(c));
            if(n!=std::wstring::npos)
                r+=alphabet[(n+alphabet.find(key[r.size()%key.size()]))%33];
        }
        if(r.empty()) throw cipher_error("Empty open text");
        return r;
    }
    /** @brief Расшифрование.
     * @param s Шифротекст.
     * @return Нормализованный открытый текст.
     * @throw cipher_error Пустой или неверный шифротекст.
     */
    std::wstring decrypt(const std::wstring& s) const {
        if(s.empty()) throw cipher_error("Empty cipher text");
        std::wstring r;
        for(auto c:s) {
            auto n=alphabet.find(c);
            if(n==std::wstring::npos) throw cipher_error("Invalid cipher text");
            r+=alphabet[(n+33-alphabet.find(key[r.size()%key.size()]))%33];
        }
        return r;
    }
};
/** @brief Маршрутная перестановка без дополнения. */
class TranspositionCipher {
    int cols;
    void validate(const std::wstring& s) const {
        if(s.empty()) throw cipher_error("Empty text");
        for(auto c:s) if(!iswprint(c)) throw cipher_error("Non-printable character");
        if(s.size()<=static_cast<size_t>(cols)) throw cipher_error("Trivial transposition");
    }
public:
    /** @brief Установка числа столбцов.
     * @param k Ключ от 2 до 10000.
     * @throw cipher_error Ключ вне диапазона.
     */
    explicit TranspositionCipher(int k):cols(k) {
        if(k<2 || k>10000) throw cipher_error("Invalid key");
    }
    /** @brief Чтение столбцов справа налево.
     * @param s Открытый текст.
     * @return Переставленные символы без дополнения.
     * @throw cipher_error Недопустимый текст или длина.
     */
    std::wstring encrypt(const std::wstring& s) const {
        validate(s); std::wstring r;
        for(int j=cols-1;j>=0;--j)
            for(size_t i=j;i<s.size();i+=cols) r+=s[i];
        return r;
    }
    /** @brief Восстановление исходного порядка.
     * @param s Шифротекст.
     * @return Исходный текст.
     * @throw cipher_error Недопустимый текст или длина.
     */
    std::wstring decrypt(const std::wstring& s) const {
        validate(s); std::wstring r(s.size(),L' '); size_t p=0;
        for(int j=cols-1;j>=0;--j)
            for(size_t i=j;i<s.size();i+=cols) r[i]=s[p++];
        return r;
    }
};
