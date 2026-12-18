#pragma once
#include <string>

class Validator {
public:
    static std::string trim(const std::string& str);
    static bool validateName(const std::string& name);
    static bool validateEmail(const std::string& email);
    static bool validatePhone(const std::string& phone);
    static bool validateDate(int year, int month, int day);
};