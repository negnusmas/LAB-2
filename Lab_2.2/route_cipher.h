#pragma once
#include <string>
#include <stdexcept>

class RouteCipherError : public std::runtime_error {
public:
    explicit RouteCipherError(const std::string& msg) : std::runtime_error(msg) {}
};

class RouteInvalidMessageError : public RouteCipherError {
public:
    explicit RouteInvalidMessageError(const std::string& msg) : RouteCipherError(msg) {}
};

class RouteInvalidKeyError : public RouteCipherError {
public:
    explicit RouteInvalidKeyError(const std::string& msg) : RouteCipherError(msg) {}
};

class RouteCipher {
public:
    // Вход и выход — в UTF-8 (чтобы корректно отображался русский в консоли Linux)
    static std::string encrypt(const std::string& message, int columns);
    static std::string decrypt(const std::string& cipher, int columns);

private:
    static void validateMessage(const std::string& message);
    static void validateColumns(int columns, size_t messageLen);
};