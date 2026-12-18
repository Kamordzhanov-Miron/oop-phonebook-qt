// Validator.cpp
#include "Validator.h"
#include <ctime>

std::string Validator::trim(const std::string& str) {
    size_t first = str.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

static bool isLatinLetter(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static bool isDigit(unsigned char c) {
    return (c >= '0' && c <= '9');
}

static bool isCyrillicByte(unsigned char c) {
    return (c == 0xD0 || c == 0xD1);
}

bool Validator::validateName(const std::string& name) {
    std::string trimmed = trim(name);
    if (trimmed.empty()) return false;

    // Первый символ — буква (лат или кирил)
    unsigned char c0 = trimmed[0];
    if (!isLatinLetter(c0) && !isCyrillicByte(c0)) return false;

    // Не заканчивается на дефис или пробел
    unsigned char cLast = trimmed.back();
    if (cLast == '-' || cLast == ' ') return false;

    // Проверяем каждый символ
    for (size_t i = 0; i < trimmed.size(); ++i) {
        unsigned char c = trimmed[i];
        if (isLatinLetter(c) || isDigit(c) || c == '-' || c == ' ') {
            continue;
        }
        if (isCyrillicByte(c)) {
            if (i + 1 < trimmed.size()) {
                ++i; // пропускаем второй байт UTF-8
                continue;
            }
        }
        return false;
    }
    return true;
}

bool Validator::validateEmail(const std::string& email) {
    std::string trimmed = trim(email);
    size_t at_pos = trimmed.find('@');
    if (at_pos == std::string::npos) return false;

    std::string local = trim(trimmed.substr(0, at_pos));
    std::string domain = trim(trimmed.substr(at_pos + 1));
    if (local.empty() || domain.empty()) return false;

    for (unsigned char c : local)
        if (!isLatinLetter(c) && !isDigit(c)) return false;
    for (unsigned char c : domain)
        if (!isLatinLetter(c) && !isDigit(c)) return false;

    return true;
}

bool Validator::validatePhone(const std::string& phone) {
    std::string trimmed = trim(phone);
    if (trimmed.size() < 11) return false;

    std::string prefix;
    if (trimmed.substr(0, 2) == "+7") prefix = "+7";
    else if (trimmed[0] == '8') prefix = "8";
    else return false;

    std::string rest = trimmed.substr(prefix.size());
    int digitCount = 0;
    bool openParen = false;

    for (unsigned char c : rest) {
        if (isDigit(c)) {
            digitCount++;
        } else if (c == '(') {
            if (openParen) return false;
            openParen = true;
        } else if (c == ')') {
            if (!openParen) return false;
            openParen = false;
        } else if (c == '-') {
            continue;
        } else {
            return false;
        }
    }
    if (openParen) return false;
    if (digitCount != 10) return false;
    return true;
}

bool Validator::validateDate(int year, int month, int day) {
    if (month < 1 || month > 12) return false;
    if (day < 1) return false;

    bool is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    int days_in_month[] = {0, 31, is_leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (day > days_in_month[month]) return false;

    time_t now = time(0);
    tm* ltm = localtime(&now);
    int current_year = 1900 + ltm->tm_year;
    int current_month = 1 + ltm->tm_mon;
    int current_day = ltm->tm_mday;

    if (year > current_year) return false;
    if (year == current_year && month > current_month) return false;
    if (year == current_year && month == current_month && day >= current_day) return false;

    return true;
}