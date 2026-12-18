#include "FileStorage.h"
#include <QFile>
#include <QTextStream>

bool FileStorage::load(QList<Contact> &contacts, const QString &filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    contacts.clear();
    QTextStream in(&file);
    in.setCodec("UTF-8");
    Contact c;
    bool inBlock = false;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line == "[Contact]") { inBlock = true; c = Contact(); continue; }
        if (inBlock) {
            if (line.isEmpty()) { if (!c.firstName.isEmpty()) contacts.append(c); inBlock = false; continue; }
            int eq = line.indexOf('=');
            if (eq == -1) continue;
            QString key = line.left(eq), val = line.mid(eq + 1);
            if (key == "id") c.id = val.toInt();
            else if (key == "first_name") c.firstName = val;
            else if (key == "last_name") c.lastName = val;
            else if (key == "middle_name") c.middleName = val;
            else if (key == "address") c.address = val;
            else if (key == "birth_date") c.birthDate = QDate::fromString(val, "yyyy-MM-dd");
            else if (key == "email") c.email = val;
            else if (key == "phones") {
                c.phones.clear();
                for (const QString &p : val.split(',')) {
                    int colon = p.indexOf(':');
                    if (colon != -1) { PhoneNumber pn; pn.type = p.left(colon); pn.number = p.mid(colon + 1); c.phones.append(pn); }
                }
            }
        }
    }
    if (inBlock && !c.firstName.isEmpty()) contacts.append(c);
    file.close();
    return true;
}

bool FileStorage::save(const QList<Contact> &contacts, const QString &filename) {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&file);
    out.setCodec("UTF-8");
    for (const Contact &c : contacts) {
        out << "[Contact]\n";
        out << "id=" << c.id << "\n";
        out << "first_name=" << c.firstName << "\n";
        out << "last_name=" << c.lastName << "\n";
        out << "middle_name=" << c.middleName << "\n";
        out << "address=" << c.address << "\n";
        out << "birth_date=" << c.birthDate.toString("yyyy-MM-dd") << "\n";
        out << "email=" << c.email << "\n";
        out << "phones=";
        for (int i = 0; i < c.phones.size(); ++i) {
            if (i > 0) out << ",";
            out << c.phones[i].type << ":" << c.phones[i].number;
        }
        out << "\n\n";
    }
    file.close();
    return true;
}