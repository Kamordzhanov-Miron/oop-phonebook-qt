#pragma once
#include <QString>
#include <QDate>

class Validator {
public:
    static bool validateName(const QString &name);
    static bool validateEmail(const QString &email);
    static bool validatePhone(const QString &phone);
    static bool validateDate(const QDate &date);
};