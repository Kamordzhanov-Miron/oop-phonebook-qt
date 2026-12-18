#pragma once
#include <QString>
#include <QDate>
#include <QList>

struct PhoneNumber {
    QString type;
    QString number;
};

class Contact {
public:
    int id;
    QString firstName, lastName, middleName, address, email;
    QDate birthDate;
    QList<PhoneNumber> phones;
    
    Contact() : id(0) {}
};