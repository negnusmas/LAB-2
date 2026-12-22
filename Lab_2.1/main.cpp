#include "gronsfeld.h"
#include <iostream>

#ifdef _WIN32
  #include <io.h>
  #include <fcntl.h>
  #include <windows.h>
  static void setupConsole() {
      _setmode(_fileno(stdout), _O_U16TEXT);
      _setmode(_fileno(stdin),  _O_U16TEXT);
  }
#else
  #include <clocale>
  static void setupConsole() {
      std::setlocale(LC_ALL, "ru_RU.UTF-8");
  }
#endif

int main() {
    setupConsole();

    try {
        std::wstring text = L"Привет, мир!";
        std::wstring key  = L"31415";
        std::wstring enc = GronsfeldWide::encrypt(text, key);
        std::wstring dec = GronsfeldWide::decrypt(enc, key);

        std::wcout << L"Исходное : " << text << L"\n";
        std::wcout << L"Шифр     : " << enc  << L"\n";
        std::wcout << L"Расшифр. : " << dec  << L"\n";
    }
    catch (const CipherError& e) {
        std::cerr << "Ошибка шифра: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Непредвиденная ошибка: " << e.what() << "\n";
    }
    return 0;
}