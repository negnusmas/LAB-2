#include "route_cipher.h"
#include <vector>

// ---- UTF-8 <-> CP1251 (только русские буквы) ----
static std::string utf8_to_cp1251(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            out.push_back(static_cast<char>(c));
            ++i;
        } else if ((c == 0xD0 || c == 0xD1) && i + 1 < s.size()) {
            unsigned char c2 = static_cast<unsigned char>(s[i + 1]);
            int code = ((c & 0x1F) << 6) | (c2 & 0x3F);
            if (code >= 0x0410 && code <= 0x044F)
                out.push_back(static_cast<char>(code - 0x0410 + 0xC0)); // А-я
            else if (code == 0x0401) out.push_back(static_cast<char>(0xA8)); // Ё
            else if (code == 0x0451) out.push_back(static_cast<char>(0xB8)); // ё
            else out.push_back('?');
            i += 2;
        } else {
            out.push_back('?');
            ++i;
        }
    }
    return out;
}

static std::string cp1251_to_utf8(const std::string& s) {
    std::string out;
    for (unsigned char c : s) {
        if (c < 0x80) {
            out.push_back(static_cast<char>(c));
        } else if (c >= 0xC0 && c <= 0xFF) {
            int code = 0x0410 + (c - 0xC0);
            out.push_back(static_cast<char>(0xD0 | (code >> 6)));
            out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
        } else if (c == 0xA8) {
            out += "\xD0\x81"; // Ё
        } else if (c == 0xB8) {
            out += "\xD1\x91"; // ё
        } else {
            out.push_back('?');
        }
    }
    return out;
}

// ---- Валидация ----
void RouteCipher::validateMessage(const std::string& message) {
    if (message.empty())
        throw RouteInvalidMessageError("Сообщение не может быть пустым.");
}

void RouteCipher::validateColumns(int columns, size_t messageLen) {
    if (columns <= 0)
        throw RouteInvalidKeyError("Число столбцов должно быть больше нуля.");
    if (static_cast<size_t>(columns) > messageLen)
        throw RouteInvalidKeyError("Число столбцов не может превышать длину сообщения.");
}

// ---- Шифрование ----
std::string RouteCipher::encrypt(const std::string& message, int columns) {
    try {
        validateMessage(message);

        // Переводим UTF-8 -> CP1251, чтобы русская буква была 1 байтом
        std::string msg = utf8_to_cp1251(message);

        validateColumns(columns, msg.size());

        size_t len = msg.size();
        size_t cols = static_cast<size_t>(columns);
        size_t rows = (len + cols - 1) / cols;

        // Заполняем таблицу по строкам
        std::vector<std::string> table(rows, std::string(cols, '\0'));
        size_t k = 0;
        for (size_t r = 0; r < rows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                if (k < len) table[r][c] = msg[k++];
            }
        }

        // Читаем по столбцам
        std::string result;
        result.reserve(len);
        for (size_t c = 0; c < cols; ++c) {
            for (size_t r = 0; r < rows; ++r) {
                if (table[r][c] != '\0') result.push_back(table[r][c]);
            }
        }

        // Возвращаем в UTF-8
        return cp1251_to_utf8(result);
    }
    catch (const RouteCipherError&) {
        throw;
    }
    catch (const std::exception& e) {
        throw RouteCipherError(std::string("Ошибка шифрования: ") + e.what());
    }
}

// ---- Расшифрование ----
std::string RouteCipher::decrypt(const std::string& cipher, int columns) {
    try {
        validateMessage(cipher);

        std::string msg = utf8_to_cp1251(cipher);
        validateColumns(columns, msg.size());

        size_t len = msg.size();
        size_t cols = static_cast<size_t>(columns);
        size_t rows = (len + cols - 1) / cols;

        // Восстанавливаем таблицу: читаем по столбцам
        std::vector<std::string> table(rows, std::string(cols, '\0'));
        size_t k = 0;
        for (size_t c = 0; c < cols; ++c) {
            for (size_t r = 0; r < rows; ++r) {
                if (k < len) table[r][c] = msg[k++];
            }
        }

        // Читаем по строкам
        std::string result;
        result.reserve(len);
        for (size_t r = 0; r < rows; ++r) {
            for (size_t c = 0; c < cols; ++c) {
                if (table[r][c] != '\0') result.push_back(table[r][c]);
            }
        }

        return cp1251_to_utf8(result);
    }
    catch (const RouteCipherError&) {
        throw;
    }
    catch (const std::exception& e) {
        throw RouteCipherError(std::string("Ошибка расшифрования: ") + e.what());
    }
}