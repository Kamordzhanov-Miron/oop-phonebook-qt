#pragma once
#include "Contact.h"
#include <string>
#include <vector>

class FileStorage {
public:
    void save(const std::string& filename, const std::vector<Contact>& contacts);
    std::vector<Contact> load(const std::string& filename);
private:
    void writeContact(FILE* file, const Contact& c);
    Contact readContact(FILE* file);
};