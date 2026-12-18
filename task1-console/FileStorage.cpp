#include "FileStorage.h"
#include <cstdio>
#include <iostream>
#include <sstream>

void FileStorage::writeContact(FILE* file, const Contact& c) {
    fprintf(file, "[Contact]\n");
    fprintf(file, "id=%d\n", c.id);
    fprintf(file, "first_name=%s\n", c.first_name.c_str());
    fprintf(file, "last_name=%s\n", c.last_name.c_str());
    fprintf(file, "middle_name=%s\n", c.middle_name.c_str());
    fprintf(file, "address=%s\n", c.address.c_str());
    fprintf(file, "birth_date=%04d-%02d-%02d\n", c.birth_year, c.birth_month, c.birth_day);
    fprintf(file, "email=%s\n", c.email.c_str());
    fprintf(file, "phones=");
    for (size_t i = 0; i < c.phones.size(); ++i) {
        if (i > 0) fprintf(file, ",");
        fprintf(file, "%s:%s", c.phones[i].type.c_str(), c.phones[i].number.c_str());
    }
    fprintf(file, "\n\n");
}

static Contact parseContact(const std::vector<std::string>& lines) {
    Contact c;
    for (const auto& line : lines) {
        if (line.empty() || line.find("[Contact]") != std::string::npos) continue;

        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);

        while (!val.empty() && (val.back() == '\n' || val.back() == '\r'))
            val.pop_back();

        if (key == "id") c.id = std::stoi(val);
        else if (key == "first_name") c.first_name = val;
        else if (key == "last_name") c.last_name = val;
        else if (key == "middle_name") c.middle_name = val;
        else if (key == "address") c.address = val;
        else if (key == "birth_date") {
            sscanf(val.c_str(), "%d-%d-%d", &c.birth_year, &c.birth_month, &c.birth_day);
        }
        else if (key == "email") c.email = val;
        else if (key == "phones") {
            size_t pos = 0;
            while (pos < val.size()) {
                size_t comma = val.find(',', pos);
                std::string token = (comma == std::string::npos) ? val.substr(pos) : val.substr(pos, comma - pos);

                size_t colon = token.find(':');
                if (colon != std::string::npos) {
                    PhoneNumber pn;
                    pn.type = token.substr(0, colon);
                    pn.number = token.substr(colon + 1);
                    c.phones.push_back(pn);
                }
                if (comma == std::string::npos) break;
                pos = comma + 1;
            }
        }
    }
    return c;
}

void FileStorage::save(const std::string& filename, const std::vector<Contact>& contacts) {
    FILE* file = fopen(filename.c_str(), "w");
    if (!file) return;
    for (const auto& c : contacts) writeContact(file, c);
    fclose(file);
}

std::vector<Contact> FileStorage::load(const std::string& filename) {
    std::vector<Contact> contacts;
    FILE* file = fopen(filename.c_str(), "r");
    if (!file) return contacts;

    char buffer[1024];
    std::vector<std::string> currentBlock;
    bool inBlock = false;

    while (fgets(buffer, sizeof(buffer), file) != nullptr) {
        std::string line(buffer);

        while (!line.empty() && (line.back() == '\n' || line.back() == '\r'))
            line.pop_back();

        if (line == "[Contact]") {
            inBlock = true;
            currentBlock.clear();
            currentBlock.push_back(line);
        } else if (inBlock) {
            if (line.empty()) {
                Contact c = parseContact(currentBlock);
                if (!c.first_name.empty()) {
                    contacts.push_back(c);
                }
                inBlock = false;
                currentBlock.clear();
            } else {
                currentBlock.push_back(line);
            }
        }
    }

    if (inBlock && !currentBlock.empty()) {
        Contact c = parseContact(currentBlock);
        if (!c.first_name.empty()) {
            contacts.push_back(c);
        }
    }

    fclose(file);
    return contacts;
}