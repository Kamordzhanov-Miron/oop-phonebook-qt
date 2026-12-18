#include <iostream>
#include <vector>
#include <limits>
#include <windows.h>
#include <algorithm>
#include "Contact.h"
#include "Validator.h"
#include "FileStorage.h"

using namespace std;

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void addContact(vector<Contact>& contacts, FileStorage& storage) {
    Contact c;
    c.id = contacts.empty() ? 1 : contacts.back().id + 1;

    cout << "--- Добавление нового контакта ---" << endl;

    cout << "First name (Имя) *: ";
    getline(cin >> ws, c.first_name);
    if (!Validator::validateName(c.first_name)) { 
        cout << "Ошибка: Некорректное имя!\n"; clearInputBuffer(); return; 
    }

    cout << "Last name (Фамилия) *: ";
    getline(cin, c.last_name);
    if (!Validator::validateName(c.last_name)) { 
        cout << "Ошибка: Некорректная фамилия!\n"; clearInputBuffer(); return; 
    }

    cout << "Middle name (Отчество, Enter чтобы пропустить): ";
    getline(cin, c.middle_name);
    if (!c.middle_name.empty() && !Validator::validateName(c.middle_name)) { 
        cout << "Ошибка: Некорректное отчество!\n"; clearInputBuffer(); return; 
    }

    cout << "Address (Адрес, Enter чтобы пропустить): ";
    getline(cin, c.address);

    cout << "Birth date (Год Месяц День): ";
    cin >> c.birth_year >> c.birth_month >> c.birth_day;
    if (!Validator::validateDate(c.birth_year, c.birth_month, c.birth_day)) { 
        cout << "Ошибка: Некорректная дата!\n"; clearInputBuffer(); return; 
    }


    cout << "Email *: ";
    cin >> c.email;
    if (!Validator::validateEmail(c.email)) { 
        cout << "Ошибка: Некорректный email!\n"; clearInputBuffer(); return; 
    }


    cout << "Phone number (Телефон) *: ";
    string phone;
    cin >> phone;
    if (!Validator::validatePhone(phone)) { 
        cout << "Ошибка: Некорректный телефон!\n"; clearInputBuffer(); return; 
    }
    
    PhoneNumber pn;
    cout << "  Тип (work/home/service): ";
    cin >> pn.type;
    pn.number = phone;
    c.phones.push_back(pn);

    cout << "Добавить еще номер? (1 - да, 0 - нет): ";
    int addMore;
    cin >> addMore;
    while(addMore == 1) {
        PhoneNumber pn2;
        cout << "  Тип (work/home/service): ";
        cin >> pn2.type;
        cout << "  Номер: ";
        cin >> pn2.number;
        if (!Validator::validatePhone(pn2.number)) { 
            cout << "  Ошибка: Некорректный телефон!\n"; clearInputBuffer(); return; 
        }
        c.phones.push_back(pn2);
        cout << "Добавить еще номер? (1 - да, 0 - нет): ";
        cin >> addMore;
    }

    contacts.push_back(c);
    storage.save("contacts.txt", contacts);
    cout << "\nКонтакт успешно добавлен!\n";
    clearInputBuffer();
}

void deleteContact(vector<Contact>& contacts, FileStorage& storage) {
    cout << "Введите ID контакта для удаления: ";
    int id;
    cin >> id;
    clearInputBuffer();

    auto it = remove_if(contacts.begin(), contacts.end(), [id](const Contact& c) {
        return c.id == id;
    });

    if (it != contacts.end()) {
        contacts.erase(it, contacts.end());
        storage.save("contacts.txt", contacts);
        cout << "Контакт удален!\n";
    } else {
        cout << "Контакт с ID " << id << " не найден!\n";
    }
}

void editContact(vector<Contact>& contacts, FileStorage& storage) {
    cout << "Введите ID контакта для редактирования: ";
    int id;
    cin >> id;
    clearInputBuffer();

    auto it = find_if(contacts.begin(), contacts.end(), [id](const Contact& c) {
        return c.id == id;
    });

    if (it == contacts.end()) {
        cout << "Контакт с ID " << id << " не найден!\n";
        return;
    }

    Contact& c = *it;
    cout << "--- Редактирование контакта ---" << endl;

    cout << "First name (Имя) [" << c.first_name << "]: ";
    string new_name;
    getline(cin >> ws, new_name);
    if (!new_name.empty()) {
        if (!Validator::validateName(new_name)) { 
            cout << "Ошибка: Некорректное имя!\n"; 
            clearInputBuffer(); 
            return; 
        }
        c.first_name = new_name;
    }

    cout << "Last name (Фамилия) [" << c.last_name << "]: ";
    string new_last;
    getline(cin, new_last);
    if (!new_last.empty()) {
        if (!Validator::validateName(new_last)) { 
            cout << "Ошибка: Некорректная фамилия!\n"; 
            clearInputBuffer(); 
            return; 
        }
        c.last_name = new_last;
    }

    cout << "Middle name (Отчество) [" << c.middle_name << "]: ";
    string new_middle;
    getline(cin, new_middle);
    if (!new_middle.empty()) {
        if (!Validator::validateName(new_middle)) { 
            cout << "Ошибка: Некорректное отчество!\n"; 
            clearInputBuffer(); 
            return; 
        }
        c.middle_name = new_middle;
    }

    cout << "Address (Адрес) [" << c.address << "]: ";
    string new_addr;
    getline(cin, new_addr);
    if (!new_addr.empty()) c.address = new_addr;

    cout << "Birth date (Год Месяц День) [" << c.birth_year << " " << c.birth_month << " " << c.birth_day << "]: ";
    int y, m, d;
    cin >> y >> m >> d;
    if (y > 0 && m > 0 && d > 0) {
        if (!Validator::validateDate(y, m, d)) { 
            cout << "Ошибка: Некорректная дата!\n"; 
            clearInputBuffer(); 
            return; 
        }
        c.birth_year = y;
        c.birth_month = m;
        c.birth_day = d;
    }

    cout << "Email [" << c.email << "]: ";
    string new_email;
    cin >> new_email;
    if (!new_email.empty()) {
        if (!Validator::validateEmail(new_email)) { 
            cout << "Ошибка: Некорректный email!\n"; 
            clearInputBuffer(); 
            return; 
        }
        c.email = new_email;
    }

    storage.save("contacts.txt", contacts);
    cout << "Контакт обновлен!\n";
    clearInputBuffer();
}

void searchContacts(const vector<Contact>& contacts) {
    cout << "Введите строку для поиска: ";
    string query;
    getline(cin >> ws, query);
    clearInputBuffer();

    cout << "\n--- Результаты поиска ---" << endl;
    bool found = false;
    for (const auto& c : contacts) {
        if (c.first_name.find(query) != string::npos ||
            c.last_name.find(query) != string::npos ||
            c.middle_name.find(query) != string::npos ||
            c.email.find(query) != string::npos ||
            c.address.find(query) != string::npos) {
            
            cout << "ID: " << c.id << " | " << c.last_name << " " << c.first_name << " " << c.middle_name << endl;
            cout << "   Email: " << c.email << endl;
            found = true;
        }
    }
    if (!found) cout << "Ничего не найдено.\n";
}

void sortContacts(vector<Contact>& contacts) {
    cout << "Сортировать по: 1-Фамилия, 2-Имя, 3-Дата рождения, 4-Email: ";
    int choice;
    cin >> choice;
    clearInputBuffer();

    switch (choice) {
        case 1:
            sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                return a.last_name < b.last_name;
            });
            break;
        case 2:
            sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                return a.first_name < b.first_name;
            });
            break;
        case 3:
            sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                if (a.birth_year != b.birth_year) return a.birth_year < b.birth_year;
                if (a.birth_month != b.birth_month) return a.birth_month < b.birth_month;
                return a.birth_day < b.birth_day;
            });
            break;
        case 4:
            sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
                return a.email < b.email;
            });
            break;
        default:
            cout << "Неверный выбор!\n";
            return;
    }
    cout << "Контакты отсортированы!\n";
}

void printContacts(const vector<Contact>& contacts) {
    if (contacts.empty()) {
        cout << "Список контактов пуст." << endl;
        return;
    }
    cout << "\n--- Список контактов ---" << endl;
    for (const auto& c : contacts) {
        cout << "ID: " << c.id << " | " << c.last_name << " " << c.first_name << " " << c.middle_name << endl;
        cout << "   Адрес: " << c.address << endl;
        cout << "   Дата: " << c.birth_year << "-" << c.birth_month << "-" << c.birth_day << endl;
        cout << "   Email: " << c.email << endl;
        for (const auto& p : c.phones) {
            cout << "   [" << p.type << "]: " << p.number << endl;
        }
        cout << "-------------------------" << endl;
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    
    FileStorage storage;
    vector<Contact> contacts = storage.load("contacts.txt");
    int choice;

    while (true) {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1. Добавить контакт" << endl;
        cout << "2. Показать все контакты" << endl;
        cout << "3. Удалить контакт" << endl;
        cout << "4. Редактировать контакт" << endl;
        cout << "5. Поиск" << endl;
        cout << "6. Сортировка" << endl;
        cout << "7. Выход" << endl;
        cout << "Ваш выбор: ";
        
        if (!(cin >> choice)) {
            clearInputBuffer();
            cout << "Ошибка ввода.\n";
            continue;
        }

        switch (choice) {
            case 1:
                clearInputBuffer();
                addContact(contacts, storage);
                break;
            case 2:
                printContacts(contacts);
                break;
            case 3:
                deleteContact(contacts, storage);
                break;
            case 4:
                editContact(contacts, storage);
                break;
            case 5:
                searchContacts(contacts);
                break;
            case 6:
                sortContacts(contacts);
                break;
            case 7:
                cout << "Выход...\n";
                system("pause");
                return 0;
            default:
                cout << "Неверный пункт меню!\n";
        }
    }
    
    return 0;
}