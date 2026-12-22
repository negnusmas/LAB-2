#include "gronsfeld.h"

const std::wstring GronsfeldWide::RUS_LOWER = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
const std::wstring GronsfeldWide::RUS_UPPER = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

void GronsfeldWide::validateMessage(const std::wstring& m) {
    if (m.empty()) throw InvalidMessageError("Сообщение не может быть пустым.");
    bool hasVisible = false;
    for (wchar_t c : m) if (!isspace(c)) { hasVisible = true; break; }
    if (!hasVisible) throw InvalidMessageError("Сообщение не может состоять только из пробелов.");
}

void GronsfeldWide::validateKey(const std::wstring& k) {
    if (k.empty()) throw InvalidKeyError("Ключ не может быть пустым.");
    for (wchar_t c : k) if (c < L'0' || c > L'9')
        throw InvalidKeyError("Ключ должен состоять только из цифр 0-9.");
}

wchar_t GronsfeldWide::shiftChar(wchar_t ch, int shift) {
    auto doShift = [&](const std::wstring& alpha) -> wchar_t {
        size_t pos = alpha.find(ch);
        if (pos == std::wstring::npos) return L'\0';
        int n = (int)alpha.size();
        int idx = ((int)pos + shift) % n;
        if (idx < 0) idx += n;
        return alpha[idx];
    };
    wchar_t r = doShift(RUS_LOWER);
    if (r != L'\0') return r;
    r = doShift(RUS_UPPER);
    if (r != L'\0') return r;
    return ch; // не русская буква
}

std::wstring GronsfeldWide::encrypt(const std::wstring& message, const std::wstring& key) {
    try {
        validateMessage(message);
        validateKey(key);
        std::wstring out; out.reserve(message.size());
        size_t keyLen = key.size(), i = 0;
        for (wchar_t ch : message) {
            if (RUS_LOWER.find(ch) != std::wstring::npos ||
                RUS_UPPER.find(ch) != std::wstring::npos) {
                int shift = key[i % keyLen] - L'0';
                out.push_back(shiftChar(ch, shift));
                ++i;
            } else out.push_back(ch);
        }
        return out;
    } catch (const CipherError&) { throw; }
      catch (const std::exception& e) { throw CipherError(std::string("Ошибка: ") + e.what()); }
}

std::wstring GronsfeldWide::decrypt(const std::wstring& cipher, const std::wstring& key) {
    try {
        validateMessage(cipher);
        validateKey(key);
        std::wstring out; out.reserve(cipher.size());
        size_t keyLen = key.size(), i = 0;
        for (wchar_t ch : cipher) {
            if (RUS_LOWER.find(ch) != std::wstring::npos ||
                RUS_UPPER.find(ch) != std::wstring::npos) {
                int shift = key[i % keyLen] - L'0';
                out.push_back(shiftChar(ch, -shift));
                ++i;
            } else out.push_back(ch);
        }
        return out;
    } catch (const CipherError&) { throw; }
      catch (const std::exception& e) { throw CipherError(std::string("Ошибка: ") + e.what()); }
}