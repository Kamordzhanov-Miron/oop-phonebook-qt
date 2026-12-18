#pragma once
#include "Contact.h"
#include <QSqlDatabase>
#include <QList>

class DbStorage {
public:
    DbStorage();
    ~DbStorage();
    bool load(QList<Contact> &contacts);
    bool add(const Contact &contact);
    bool remove(int id);
    bool update(const Contact &contact);
private:
    QSqlDatabase db;
};