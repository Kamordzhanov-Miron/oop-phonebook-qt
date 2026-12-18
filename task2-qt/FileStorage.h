#pragma once
#include "Contact.h"
#include <QList>

class FileStorage {
public:
    bool load(QList<Contact> &contacts, const QString &filename);
    bool save(const QList<Contact> &contacts, const QString &filename);
};