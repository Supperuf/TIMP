/** @file main.cpp
 * @brief Консольный интерфейс шифратора.
 */
#include "TranspositionCipher.h"
#include "utf8.h"
#include "cipher_error.h"
#include <iostream>
#include <stdexcept>

/** @brief Считывает ключ, выбирает операцию и выводит результат.
 * @return 0 при успехе, 1 при ошибке ввода.
 */
int main() {
    try {
        std::string line;
        std::cout << "Количество столбцов: ";
        if (!std::getline(std::cin, line)) return 0;
        std::size_t end = 0;
        const int key = std::stoi(line, &end);
        if (end != line.size())
            throw std::invalid_argument("Key must be an integer");
        TranspositionCipher cipher(key);
        for (;;) {
            std::cout << "1 - шифрование, 2 - расшифрование, 0 - выход: ";
            if (!std::getline(std::cin, line) || line == "0") return 0;
            if (line != "1" && line != "2") {
                std::cout << "Неверная операция\n";
                continue;
            }
            const bool encrypting = line == "1";
            std::cout << "Текст: ";
            if (!std::getline(std::cin, line)) return 0;
            const auto text = from_utf8(line);
            const auto result = encrypting ? cipher.encrypt(text)
                                           : cipher.decrypt(text);
            std::cout << "Результат: " << to_utf8(result) << '\n';
        }
    } catch (const cipher_error& error) {
        std::cout << "Error: " << error.what() << '\n';
        return 1;
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << '\n';
        return 1;
    }
}
