#include "TranspositionCipher.h"
#include "test_support.h"

CASE(TKey_Zero) {
    THROWS(TranspositionCipher(0), cipher_error);
}

CASE(TKey_Negative) {
    THROWS(TranspositionCipher(-2), cipher_error);
}

CASE(TKey_One) {
    THROWS(TranspositionCipher(1), cipher_error);
}

CASE(TKey_TooLarge) {
    THROWS(TranspositionCipher(10001), cipher_error);
}

CASE(TKey_Valid) {
    EQUAL(std::wstring(L"ИТРЕПВ"), TranspositionCipher(3).encrypt(L"ПРИВЕТ"));
}

CASE(TEncrypt_Complete) {
    EQUAL(std::wstring(L"ИТРЕПВ"), TranspositionCipher(3).encrypt(L"ПРИВЕТ"));
}

CASE(TEncrypt_Ragged) {
    EQUAL(std::wstring(L"ИТРЕПВ!"), TranspositionCipher(3).encrypt(L"ПРИВЕТ!"));
}

CASE(TEncrypt_Latin) {
    EQUAL(std::wstring(L"s1e 3Tt2"), TranspositionCipher(3).encrypt(L"Test 123"));
}

CASE(TEncrypt_Punct) {
    EQUAL(std::wstring(L"итм!ре рПв,и"), TranspositionCipher(3).encrypt(L"Привет, мир!"));
}

CASE(TEncrypt_Spaces) {
    EQUAL(std::wstring(L"     "), TranspositionCipher(3).encrypt(L"     "));
}

CASE(TEncrypt_Empty) {
    THROWS(TranspositionCipher(3).encrypt(L""), cipher_error);
}

CASE(TEncrypt_EqualKey) {
    THROWS(TranspositionCipher(3).encrypt(L"ABC"), cipher_error);
}

CASE(TEncrypt_LongKey) {
    THROWS(TranspositionCipher(3).encrypt(L"AB"), cipher_error);
}

CASE(TEncrypt_Control) {
    THROWS(TranspositionCipher(3).encrypt(L"A\tBC"), cipher_error);
}

CASE(TDecrypt_Complete) {
    EQUAL(std::wstring(L"ПРИВЕТ"), TranspositionCipher(3).decrypt(L"ИТРЕПВ"));
}

CASE(TDecrypt_Ragged) {
    EQUAL(std::wstring(L"ПРИВЕТ!"), TranspositionCipher(3).decrypt(L"ИТРЕПВ!"));
}

CASE(TDecrypt_Latin) {
    EQUAL(std::wstring(L"Test 123"), TranspositionCipher(3).decrypt(L"s1e 3Tt2"));
}

CASE(TDecrypt_Punct) {
    EQUAL(std::wstring(L"Привет, мир!"), TranspositionCipher(3).decrypt(L"итм!ре рПв,и"));
}

CASE(TDecrypt_Spaces) {
    EQUAL(std::wstring(L"     "), TranspositionCipher(3).decrypt(L"     "));
}

CASE(TDecrypt_Empty) {
    THROWS(TranspositionCipher(3).decrypt(L""), cipher_error);
}

CASE(TDecrypt_EqualKey) {
    THROWS(TranspositionCipher(3).decrypt(L"ABC"), cipher_error);
}

CASE(TDecrypt_LongKey) {
    THROWS(TranspositionCipher(3).decrypt(L"AB"), cipher_error);
}

CASE(TDecrypt_Control) {
    THROWS(TranspositionCipher(3).decrypt(L"A\tBC"), cipher_error);
}
