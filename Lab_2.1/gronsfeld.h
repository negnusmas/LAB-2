#pragma once
#include <string>
#include <stdexcept>

class CipherError : public std::runtime_error {
public:
    explicit CipherError(const std::string& msg) : std::runtime_error(msg) {}
};
class InvalidMessageError : public CipherError {
public:
    explicit InvalidMessageError(const std::string& msg) : CipherError(msg) {}
};
class InvalidKeyError : public CipherError {
public:
    explicit InvalidKeyError(const std::string& msg) : CipherError(msg) {}
};

class GronsfeldWide {
public:
    static std::wstring encrypt(const std::wstring& message, const std::wstring& key);
    static std::wstring decrypt(const std::wstring& cipher,  const std::wstring& key);

private:
    static const std::wstring RUS_LOWER; // L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
    static const std::wstring RUS_UPPER; // L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
    static void validateMessage(const std::wstring& m);
    static void validateKey(const std::wstring& k);
    static wchar_t shiftChar(wchar_t ch, int shift);
};