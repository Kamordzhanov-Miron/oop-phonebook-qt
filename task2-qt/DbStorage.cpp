#include "DbStorage.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DbStorage::DbStorage() {
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setDatabaseName("phonebook");
    db.setUserName("postgres");
    db.setPassword("qwer1234");
    db.setPort(5432);
    if (!db.open()) {
        qDebug() << "DB Error:" << db.lastError().text();
    } else {
        QSqlQuery q;
        q.exec("CREATE TABLE IF NOT EXISTS contacts (id SERIAL PRIMARY KEY, first_name VARCHAR NOT NULL, last_name VARCHAR NOT NULL, middle_name VARCHAR, address VARCHAR, birth_date DATE, email VARCHAR NOT NULL)");
        q.exec("CREATE TABLE IF NOT EXISTS phones (id SERIAL PRIMARY KEY, contact_id INTEGER REFERENCES contacts(id) ON DELETE CASCADE, type VARCHAR NOT NULL, number VARCHAR NOT NULL)");
    }
}

DbStorage::~DbStorage() { if (db.isOpen()) db.close(); }

bool DbStorage::load(QList<Contact> &contacts) {
    contacts.clear();
    QSqlQuery q("SELECT id, first_name, last_name, middle_name, address, birth_date, email FROM contacts ORDER BY id");
    while (q.next()) {
        Contact c;
        c.id = q.value(0).toInt();
        c.firstName = q.value(1).toString();
        c.lastName = q.value(2).toString();
        c.middleName = q.value(3).toString();
        c.address = q.value(4).toString();
        c.birthDate = q.value(5).toDate();
        c.email = q.value(6).toString();
        QSqlQuery pq(QString("SELECT type, number FROM phones WHERE contact_id = %1").arg(c.id));
        while (pq.next()) { PhoneNumber pn; pn.type = pq.value(0).toString(); pn.number = pq.value(1).toString(); c.phones.append(pn); }
        contacts.append(c);
    }
    return true;
}

bool DbStorage::add(const Contact &contact) {
    QSqlQuery q;
    q.prepare("INSERT INTO contacts (first_name, last_name, middle_name, address, birth_date, email) VALUES (:fn, :ln, :mn, :addr, :bd, :em) RETURNING id");
    q.bindValue(":fn", contact.firstName); q.bindValue(":ln", contact.lastName);
    q.bindValue(":mn", contact.middleName); q.bindValue(":addr", contact.address);
    q.bindValue(":bd", contact.birthDate); q.bindValue(":em", contact.email);
    if (!q.exec()) return false;
    if (q.next()) {
        int newId = q.value(0).toInt();
        for (const PhoneNumber &pn : contact.phones) {
            QSqlQuery pq;
            pq.prepare("INSERT INTO phones (contact_id, type, number) VALUES (:cid, :type, :num)");
            pq.bindValue(":cid", newId); pq.bindValue(":type", pn.type); pq.bindValue(":num", pn.number);
            pq.exec();
        }
    }
    return true;
}

bool DbStorage::remove(int id) {
    QSqlQuery q;
    q.prepare("DELETE FROM contacts WHERE id = :id");
    q.bindValue(":id", id);
    return q.exec();
}

bool DbStorage::update(const Contact &contact) {
    QSqlQuery q;
    q.prepare("UPDATE contacts SET first_name=:fn, last_name=:ln, middle_name=:mn, address=:addr, birth_date=:bd, email=:em WHERE id=:id");
    q.bindValue(":fn", contact.firstName); q.bindValue(":ln", contact.lastName);
    q.bindValue(":mn", contact.middleName); q.bindValue(":addr", contact.address);
    q.bindValue(":bd", contact.birthDate); q.bindValue(":em", contact.email);
    q.bindValue(":id", contact.id);
    if (!q.exec()) return false;
    QSqlQuery del("DELETE FROM phones WHERE contact_id = :id");
    del.bindValue(":id", contact.id); del.exec();
    for (const PhoneNumber &pn : contact.phones) {
        QSqlQuery pq;
        pq.prepare("INSERT INTO phones (contact_id, type, number) VALUES (:cid, :type, :num)");
        pq.bindValue(":cid", contact.id); pq.bindValue(":type", pn.type); pq.bindValue(":num", pn.number);
        pq.exec();
    }
    return true;
}