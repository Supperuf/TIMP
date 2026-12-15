#include <UnitTest++/UnitTest++.h>
#include "ciphers.h"
#include <clocale>
TEST(Case1) { CHECK((modAlphaCipher(L"БВГ").encrypt(L"ААААА")) == L"БВГБВ"); }
TEST(Case2) { CHECK((modAlphaCipher(L"БВГДЕЁ").encrypt(L"ААААА")) == L"БВГДЕ"); }
TEST(Case3) { CHECK((modAlphaCipher(L"бвг").encrypt(L"ААААА")) == L"БВГБВ"); }
TEST(Case4) { CHECK_THROW((void)(modAlphaCipher(L"Б1")), cipher_error); }
TEST(Case5) { CHECK_THROW((void)(modAlphaCipher(L"Б,В")), cipher_error); }
TEST(Case6) { CHECK_THROW((void)(modAlphaCipher(L"Б В")), cipher_error); }
TEST(Case7) { CHECK_THROW((void)(modAlphaCipher(L"")), cipher_error); }
TEST(Case8) { CHECK_THROW((void)(modAlphaCipher(L"ААА")), cipher_error); }
TEST(Case9) { CHECK_THROW((void)(modAlphaCipher(L"ABC")), cipher_error); }
TEST(Case10) { CHECK((modAlphaCipher(L"Б").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ")) == L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"); }
TEST(Case11) { CHECK((modAlphaCipher(L"Б").encrypt(L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя")) == L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"); }
TEST(Case12) { CHECK((modAlphaCipher(L"Б").encrypt(L"А, Б!")) == L"БВ"); }
TEST(Case13) { CHECK((modAlphaCipher(L"Б").encrypt(L"А2026Б")) == L"БВ"); }
TEST(Case14) { CHECK((modAlphaCipher(L"Я").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ")) == L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ"); }
TEST(Case15) { CHECK_THROW((void)(modAlphaCipher(L"Б").encrypt(L"")), cipher_error); }
TEST(Case16) { CHECK_THROW((void)(modAlphaCipher(L"Б").encrypt(L"123")), cipher_error); }
TEST(Case17) { CHECK_THROW((void)(modAlphaCipher(L"Б").encrypt(L"ABC")), cipher_error); }
TEST(Case18) { CHECK((modAlphaCipher(L"Б").decrypt(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА")) == L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"); }
TEST(Case19) { CHECK((modAlphaCipher(L"Я").decrypt(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ")) == L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"); }
TEST(Case20) { CHECK_THROW((void)(modAlphaCipher(L"Б").decrypt(L"б")), cipher_error); }
TEST(Case21) { CHECK_THROW((void)(modAlphaCipher(L"Б").decrypt(L"Б В")), cipher_error); }
TEST(Case22) { CHECK_THROW((void)(modAlphaCipher(L"Б").decrypt(L"Б1")), cipher_error); }
TEST(Case23) { CHECK_THROW((void)(modAlphaCipher(L"Б").decrypt(L"Б,В")), cipher_error); }
TEST(Case24) { CHECK_THROW((void)(modAlphaCipher(L"Б").decrypt(L"")), cipher_error); }
TEST(Case25) { CHECK_THROW((void)(modAlphaCipher(L"Б").decrypt(L"ABC")), cipher_error); }
TEST(Case26) { CHECK_THROW((void)(TranspositionCipher(0)), cipher_error); }
TEST(Case27) { CHECK_THROW((void)(TranspositionCipher(-2)), cipher_error); }
TEST(Case28) { CHECK_THROW((void)(TranspositionCipher(1)), cipher_error); }
TEST(Case29) { CHECK_THROW((void)(TranspositionCipher(10001)), cipher_error); }
TEST(Case30) { CHECK((TranspositionCipher(3).encrypt(L"ПРИВЕТ")) == L"ИТРЕПВ"); }
TEST(Case31) { CHECK((TranspositionCipher(3).encrypt(L"ПРИВЕТ")) == L"ИТРЕПВ"); }
TEST(Case32) { CHECK((TranspositionCipher(3).decrypt(L"ИТРЕПВ")) == L"ПРИВЕТ"); }
TEST(Case33) { CHECK((TranspositionCipher(3).encrypt(L"ПРИВЕТ!")) == L"ИТРЕПВ!"); }
TEST(Case34) { CHECK((TranspositionCipher(3).decrypt(L"ИТРЕПВ!")) == L"ПРИВЕТ!"); }
TEST(Case35) { CHECK((TranspositionCipher(3).encrypt(L"Test 123")) == L"s1e 3Tt2"); }
TEST(Case36) { CHECK((TranspositionCipher(3).decrypt(L"s1e 3Tt2")) == L"Test 123"); }
TEST(Case37) { CHECK((TranspositionCipher(3).encrypt(L"Привет, мир!")) == L"итм!ре рПв,и"); }
TEST(Case38) { CHECK((TranspositionCipher(3).decrypt(L"итм!ре рПв,и")) == L"Привет, мир!"); }
TEST(Case39) { CHECK((TranspositionCipher(3).encrypt(L"    ")) == L"    "); }
TEST(Case40) { CHECK((TranspositionCipher(3).decrypt(L"    ")) == L"    "); }
TEST(Case41) { CHECK_THROW((void)(TranspositionCipher(3).encrypt(L"")), cipher_error); }
TEST(Case42) { CHECK_THROW((void)(TranspositionCipher(3).encrypt(L"ABC")), cipher_error); }
TEST(Case43) { CHECK_THROW((void)(TranspositionCipher(3).encrypt(L"AB")), cipher_error); }
TEST(Case44) { CHECK_THROW((void)(TranspositionCipher(3).encrypt(L"A\tBC")), cipher_error); }
TEST(Case45) { CHECK_THROW((void)(TranspositionCipher(3).decrypt(L"")), cipher_error); }
TEST(Case46) { CHECK_THROW((void)(TranspositionCipher(3).decrypt(L"ABC")), cipher_error); }
TEST(Case47) { CHECK_THROW((void)(TranspositionCipher(3).decrypt(L"AB")), cipher_error); }
TEST(Case48) { CHECK_THROW((void)(TranspositionCipher(3).decrypt(L"A\tBC")), cipher_error); }
int main() { std::setlocale(LC_ALL,"C.UTF-8"); return UnitTest::RunAllTests(); }