#pragma once
#include <QMainWindow>
#include <QTableView>
#include <QStandardItemModel>
#include <QLineEdit>
#include <QPushButton>
#include <QList>
#include "Contact.h"
#include "FileStorage.h"
#include "DbStorage.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(const QString &storageType, QWidget *parent = nullptr);
private slots:
    void addContact();
    void deleteContact();
    void editContact();
    void searchContacts();
    void refreshTable();
private:
    QTableView *tableView;
    QStandardItemModel *model;
    QLineEdit *searchEdit;
    QList<Contact> contacts;
    QString storageType;
    FileStorage fileStorage;
    DbStorage *dbStorage;
    void setupUI();
    void loadData();
};