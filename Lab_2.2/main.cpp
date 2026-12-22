#include "route_cipher.h"
#include <iostream>
#include <limits>

int main() {
    std::string text;
    int columns = 0;

    std::cout << "Введите текст для шифрования: ";
    std::getline(std::cin, text);   // getline, чтобы можно было вводить пробелы

    std::cout << "Введите число столбцов (ключ): ";
    std::cin >> columns;

    try {
        std::string enc = RouteCipher::encrypt(text, columns);
        std::string dec = RouteCipher::decrypt(enc, columns);

        std::cout << "\nИсходное : " << text << "\n";
        std::cout << "Шифр     : " << enc  << "\n";
        std::cout << "Расшифр. : " << dec  << "\n";
    }
    catch (const RouteInvalidMessageError& e) {
        std::cerr << "Ошибка сообщения: " << e.what() << "\n";
    }
    catch (const RouteInvalidKeyError& e) {
        std::cerr << "Ошибка ключа: " << e.what() << "\n";
    }
    catch (const RouteCipherError& e) {
        std::cerr << "Ошибка шифра: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Непредвиденная ошибка: " << e.what() << "\n";
    }

    return 0;
}