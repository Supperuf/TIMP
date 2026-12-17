#include "modAlphaCipher.h"
#include "test_support.h"

CASE(AKey_Valid) {
    EQUAL(std::wstring(L"БВГБВ"), modAlphaCipher(L"БВГ").encrypt(L"ААААА"));
}

CASE(AKey_Long) {
    EQUAL(std::wstring(L"БВГДЕ"), modAlphaCipher(L"БВГДЕЁ").encrypt(L"ААААА"));
}

CASE(AKey_Lower) {
    EQUAL(std::wstring(L"БВГБВ"), modAlphaCipher(L"бвг").encrypt(L"ААААА"));
}

CASE(AKey_Digits) {
    THROWS(modAlphaCipher(L"Б1"), cipher_error);
}

CASE(AKey_Punct) {
    THROWS(modAlphaCipher(L"Б,В"), cipher_error);
}

CASE(AKey_Space) {
    THROWS(modAlphaCipher(L"Б В"), cipher_error);
}

CASE(AKey_Empty) {
    THROWS(modAlphaCipher(L""), cipher_error);
}

CASE(AKey_Weak) {
    THROWS(modAlphaCipher(L"ААА"), cipher_error);
}

CASE(AKey_Latin) {
    THROWS(modAlphaCipher(L"ABC"), cipher_error);
}

CASE(AEncrypt_Alphabet) {
    EQUAL(std::wstring(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"), modAlphaCipher(L"Б").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"));
}

CASE(AEncrypt_Lower) {
    EQUAL(std::wstring(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"), modAlphaCipher(L"Б").encrypt(L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя"));
}

CASE(AEncrypt_Punctuation) {
    EQUAL(std::wstring(L"БВ"), modAlphaCipher(L"Б").encrypt(L"А, Б!"));
}

CASE(AEncrypt_Digits) {
    EQUAL(std::wstring(L"БВ"), modAlphaCipher(L"Б").encrypt(L"А2026Б"));
}

CASE(AEncrypt_Wrap) {
    EQUAL(std::wstring(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ"), modAlphaCipher(L"Я").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"));
}

CASE(AEncrypt_Empty) {
    THROWS(modAlphaCipher(L"Б").encrypt(L""), cipher_error);
}

CASE(AEncrypt_NoLetters) {
    THROWS(modAlphaCipher(L"Б").encrypt(L"123"), cipher_error);
}

CASE(AEncrypt_Latin) {
    THROWS(modAlphaCipher(L"Б").encrypt(L"ABC"), cipher_error);
}

CASE(ADecrypt_Alphabet) {
    EQUAL(std::wstring(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"), modAlphaCipher(L"Б").decrypt(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"));
}

CASE(ADecrypt_Wrap) {
    EQUAL(std::wstring(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"), modAlphaCipher(L"Я").decrypt(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ"));
}

CASE(ADecrypt_Lower) {
    THROWS(modAlphaCipher(L"Б").decrypt(L"б"), cipher_error);
}

CASE(ADecrypt_Space) {
    THROWS(modAlphaCipher(L"Б").decrypt(L"Б В"), cipher_error);
}

CASE(ADecrypt_Digits) {
    THROWS(modAlphaCipher(L"Б").decrypt(L"Б1"), cipher_error);
}

CASE(ADecrypt_Punct) {
    THROWS(modAlphaCipher(L"Б").decrypt(L"Б,В"), cipher_error);
}

CASE(ADecrypt_Empty) {
    THROWS(modAlphaCipher(L"Б").decrypt(L""), cipher_error);
}

CASE(ADecrypt_Latin) {
    THROWS(modAlphaCipher(L"Б").decrypt(L"ABC"), cipher_error);
}
