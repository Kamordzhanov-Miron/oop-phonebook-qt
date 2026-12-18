#include "Validator.h"
#include <QRegularExpression>

bool Validator::validateName(const QString &name) {
    QString t = name.trimmed();
    if (t.isEmpty()) return false;
    QRegularExpression re("^[А-Яа-яA-Za-zЁё][А-Яа-яA-Za-zЁё0-9 \\-]*[А-Яа-яA-Za-zЁё0-9]$|^[А-Яа-яA-Za-zЁё]$");
    return re.match(t).hasMatch();
}

bool Validator::validateEmail(const QString &email) {
    QString t = email.trimmed();
    int at = t.indexOf('@');
    if (at == -1) return false;
    QString local = t.left(at).trimmed();
    QString domain = t.mid(at + 1).trimmed();
    QRegularExpression re("^[a-zA-Z0-9]+@[a-zA-Z0-9]+$");
    return re.match(local + "@" + domain).hasMatch();
}

bool Validator::validatePhone(const QString &phone) {
    QString t = phone.trimmed();
    QRegularExpression re("^(\\+7|8)(\\(\\d{3}\\)\\d{3}-?\\d{2}-?\\d{2}|\\d{10})$");
    return re.match(t).hasMatch();
}

bool Validator::validateDate(const QDate &date) {
    return date.isValid() && date < QDate::currentDate();
}