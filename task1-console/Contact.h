#pragma once
#include <string>
#include <vector>

struct PhoneNumber {
    std::string type;
    std::string number;
};

class Contact {
public:
    int id;
    std::string first_name;
    std::string last_name;
    std::string middle_name;
    std::string address;
    int birth_year, birth_month, birth_day;
    std::string email;
    std::vector<PhoneNumber> phones;

    Contact();
    Contact(int id, const std::string& fn, const std::string& ln, const std::string& mn,
            const std::string& addr, int y, int m, int d, const std::string& em);
};