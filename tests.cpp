#include "ciphers.h"
#include <iostream>
#include <clocale>
int main() {
  std::setlocale(LC_ALL,"C.UTF-8");
  int passed=0;
  if((modAlphaCipher(L"БВГ").encrypt(L"ААААА"))==L"БВГБВ") { ++passed; std::cout << "1 PASS\n"; } else std::cout << "1 FAIL\n";
  if((modAlphaCipher(L"БВГДЕЁ").encrypt(L"ААААА"))==L"БВГДЕ") { ++passed; std::cout << "2 PASS\n"; } else std::cout << "2 FAIL\n";
  if((modAlphaCipher(L"бвг").encrypt(L"ААААА"))==L"БВГБВ") { ++passed; std::cout << "3 PASS\n"; } else std::cout << "3 FAIL\n";
  try { (void)(modAlphaCipher(L"Б1")); std::cout << "4 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "4 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б,В")); std::cout << "5 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "5 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б В")); std::cout << "6 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "6 PASS\n"; }
  try { (void)(modAlphaCipher(L"")); std::cout << "7 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "7 PASS\n"; }
  try { (void)(modAlphaCipher(L"ААА")); std::cout << "8 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "8 PASS\n"; }
  try { (void)(modAlphaCipher(L"ABC")); std::cout << "9 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "9 PASS\n"; }
  if((modAlphaCipher(L"Б").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"))==L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА") { ++passed; std::cout << "10 PASS\n"; } else std::cout << "10 FAIL\n";
  if((modAlphaCipher(L"Б").encrypt(L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя"))==L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА") { ++passed; std::cout << "11 PASS\n"; } else std::cout << "11 FAIL\n";
  if((modAlphaCipher(L"Б").encrypt(L"А, Б!"))==L"БВ") { ++passed; std::cout << "12 PASS\n"; } else std::cout << "12 FAIL\n";
  if((modAlphaCipher(L"Б").encrypt(L"А2026Б"))==L"БВ") { ++passed; std::cout << "13 PASS\n"; } else std::cout << "13 FAIL\n";
  if((modAlphaCipher(L"Я").encrypt(L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"))==L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ") { ++passed; std::cout << "14 PASS\n"; } else std::cout << "14 FAIL\n";
  try { (void)(modAlphaCipher(L"Б").encrypt(L"")); std::cout << "15 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "15 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").encrypt(L"123")); std::cout << "16 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "16 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").encrypt(L"ABC")); std::cout << "17 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "17 PASS\n"; }
  if((modAlphaCipher(L"Б").decrypt(L"БВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯА"))==L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ") { ++passed; std::cout << "18 PASS\n"; } else std::cout << "18 FAIL\n";
  if((modAlphaCipher(L"Я").decrypt(L"ЯАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮ"))==L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ") { ++passed; std::cout << "19 PASS\n"; } else std::cout << "19 FAIL\n";
  try { (void)(modAlphaCipher(L"Б").decrypt(L"б")); std::cout << "20 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "20 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").decrypt(L"Б В")); std::cout << "21 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "21 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").decrypt(L"Б1")); std::cout << "22 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "22 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").decrypt(L"Б,В")); std::cout << "23 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "23 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").decrypt(L"")); std::cout << "24 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "24 PASS\n"; }
  try { (void)(modAlphaCipher(L"Б").decrypt(L"ABC")); std::cout << "25 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "25 PASS\n"; }
  try { (void)(TranspositionCipher(0)); std::cout << "26 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "26 PASS\n"; }
  try { (void)(TranspositionCipher(-2)); std::cout << "27 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "27 PASS\n"; }
  try { (void)(TranspositionCipher(1)); std::cout << "28 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "28 PASS\n"; }
  try { (void)(TranspositionCipher(10001)); std::cout << "29 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "29 PASS\n"; }
  if((TranspositionCipher(3).encrypt(L"ПРИВЕТ"))==L"ИТРЕПВ") { ++passed; std::cout << "30 PASS\n"; } else std::cout << "30 FAIL\n";
  if((TranspositionCipher(3).encrypt(L"ПРИВЕТ"))==L"ИТРЕПВ") { ++passed; std::cout << "31 PASS\n"; } else std::cout << "31 FAIL\n";
  if((TranspositionCipher(3).decrypt(L"ИТРЕПВ"))==L"ПРИВЕТ") { ++passed; std::cout << "32 PASS\n"; } else std::cout << "32 FAIL\n";
  if((TranspositionCipher(3).encrypt(L"ПРИВЕТ!"))==L"ИТРЕПВ!") { ++passed; std::cout << "33 PASS\n"; } else std::cout << "33 FAIL\n";
  if((TranspositionCipher(3).decrypt(L"ИТРЕПВ!"))==L"ПРИВЕТ!") { ++passed; std::cout << "34 PASS\n"; } else std::cout << "34 FAIL\n";
  if((TranspositionCipher(3).encrypt(L"Test 123"))==L"s1e 3Tt2") { ++passed; std::cout << "35 PASS\n"; } else std::cout << "35 FAIL\n";
  if((TranspositionCipher(3).decrypt(L"s1e 3Tt2"))==L"Test 123") { ++passed; std::cout << "36 PASS\n"; } else std::cout << "36 FAIL\n";
  if((TranspositionCipher(3).encrypt(L"Привет, мир!"))==L"итм!ре рПв,и") { ++passed; std::cout << "37 PASS\n"; } else std::cout << "37 FAIL\n";
  if((TranspositionCipher(3).decrypt(L"итм!ре рПв,и"))==L"Привет, мир!") { ++passed; std::cout << "38 PASS\n"; } else std::cout << "38 FAIL\n";
  if((TranspositionCipher(3).encrypt(L"    "))==L"    ") { ++passed; std::cout << "39 PASS\n"; } else std::cout << "39 FAIL\n";
  if((TranspositionCipher(3).decrypt(L"    "))==L"    ") { ++passed; std::cout << "40 PASS\n"; } else std::cout << "40 FAIL\n";
  try { (void)(TranspositionCipher(3).encrypt(L"")); std::cout << "41 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "41 PASS\n"; }
  try { (void)(TranspositionCipher(3).encrypt(L"ABC")); std::cout << "42 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "42 PASS\n"; }
  try { (void)(TranspositionCipher(3).encrypt(L"AB")); std::cout << "43 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "43 PASS\n"; }
  try { (void)(TranspositionCipher(3).encrypt(L"A\tBC")); std::cout << "44 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "44 PASS\n"; }
  try { (void)(TranspositionCipher(3).decrypt(L"")); std::cout << "45 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "45 PASS\n"; }
  try { (void)(TranspositionCipher(3).decrypt(L"ABC")); std::cout << "46 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "46 PASS\n"; }
  try { (void)(TranspositionCipher(3).decrypt(L"AB")); std::cout << "47 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "47 PASS\n"; }
  try { (void)(TranspositionCipher(3).decrypt(L"A\tBC")); std::cout << "48 FAIL\n"; } catch(const cipher_error&) { ++passed; std::cout << "48 PASS\n"; }
  std::cout << passed << "/48 passed\n";
  return passed!=48;
}