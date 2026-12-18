#include "MainWindow.h"
#include "Validator.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <QSortFilterProxyModel>

MainWindow::MainWindow(const QString &storageType, QWidget *parent)
    : QMainWindow(parent), storageType(storageType), dbStorage(nullptr) {
    setupUI();
    loadData();
}

void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);
    
    // Поиск
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Поиск по ФИО, email, адресу...");
    QPushButton *searchBtn = new QPushButton("Найти");
    connect(searchBtn, &QPushButton::clicked, this, &MainWindow::searchContacts);
    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(searchBtn);
    layout->addLayout(searchLayout);
    
    // Кнопки
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *addBtn = new QPushButton("Добавить");
    QPushButton *editBtn = new QPushButton("Редактировать");
    QPushButton *deleteBtn = new QPushButton("Удалить");
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addContact);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::editContact);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::deleteContact);
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    layout->addLayout(btnLayout);
    
    // Таблица
    tableView = new QTableView();
    model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({"ID", "Фамилия", "Имя", "Отчество", "Email", "Дата рождения", "Адрес", "Телефоны"});
    tableView->setModel(model);
    tableView->setSortingEnabled(true);
    tableView->horizontalHeader()->setStretchLastSection(true);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(tableView);
    
    setCentralWidget(central);
    setWindowTitle(QString("Телефонный справочник - ") + (storageType == "db" ? "PostgreSQL" : "Файл"));
}

void MainWindow::loadData() {
    if (storageType == "db") {
        dbStorage = new DbStorage();
        dbStorage->load(contacts);
    } else {
        fileStorage.load(contacts, "contacts.txt");
    }
    refreshTable();
}

void MainWindow::refreshTable() {
    model->removeRows(0, model->rowCount());
    for (const Contact &c : contacts) {
        QString phones;
        for (const PhoneNumber &p : c.phones) phones += p.type + ": " + p.number + "\n";
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(c.id))
            << new QStandardItem(c.lastName)
            << new QStandardItem(c.firstName)
            << new QStandardItem(c.middleName)
            << new QStandardItem(c.email)
            << new QStandardItem(c.birthDate.toString("dd.MM.yyyy"))
            << new QStandardItem(c.address)
            << new QStandardItem(phones);
        model->appendRow(row);
    }
}

void MainWindow::addContact() {
    QString fn = QInputDialog::getText(this, "Имя", "Имя:");
    if (!Validator::validateName(fn)) { QMessageBox::warning(this, "Ошибка", "Некорректное имя"); return; }
    
    QString ln = QInputDialog::getText(this, "Фамилия", "Фамилия:");
    if (!Validator::validateName(ln)) { QMessageBox::warning(this, "Ошибка", "Некорректная фамилия"); return; }
    
    QString mn = QInputDialog::getText(this, "Отчество", "Отчество (можно оставить пустым):");
    if (!mn.isEmpty() && !Validator::validateName(mn)) { QMessageBox::warning(this, "Ошибка", "Некорректное отчество"); return; }
    
    QString email = QInputDialog::getText(this, "Email", "Email:");
    if (!Validator::validateEmail(email)) { QMessageBox::warning(this, "Ошибка", "Некорректный email"); return; }
    
    // ОБЯЗАТЕЛЬНЫЙ первый номер
    QString phone = QInputDialog::getText(this, "Телефон", "Телефон (обязательно, например +79110140189):");
    if (!Validator::validatePhone(phone)) { QMessageBox::warning(this, "Ошибка", "Некорректный телефон"); return; }
    
    QString phoneType = QInputDialog::getText(this, "Тип телефона", "Тип (work/home/service):");
    if (phoneType.isEmpty()) phoneType = "work";
    
    QString addr = QInputDialog::getText(this, "Адрес", "Адрес (можно оставить пустым):");
    
    QString dateStr = QInputDialog::getText(this, "Дата рождения", "Дата рождения в формате ГГГГ-ММ-ДД (например 2007-02-20):");
    QDate bd = QDate::fromString(dateStr, "yyyy-MM-dd");
    if (!Validator::validateDate(bd)) { QMessageBox::warning(this, "Ошибка", "Некорректная дата"); return; }
    
    // Создаём контакт с первым номером
    Contact c;
    c.id = contacts.isEmpty() ? 1 : contacts.last().id + 1;
    c.firstName = fn; c.lastName = ln; c.middleName = mn;
    c.email = email; c.address = addr; c.birthDate = bd;
    
    PhoneNumber pn; pn.type = phoneType; pn.number = phone;
    c.phones.append(pn);
    
    // ЦИКЛ: спрашиваем, добавить ли ещё номера
    while (QMessageBox::question(this, "Добавить номер", 
            "Добавить ещё один телефонный номер?", 
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        
        QString extraPhone = QInputDialog::getText(this, "Телефон", "Телефон:");
        if (!Validator::validatePhone(extraPhone)) { 
            QMessageBox::warning(this, "Ошибка", "Некорректный телефон"); 
            continue; 
        }
        QString extraType = QInputDialog::getText(this, "Тип", "Тип (work/home/service):");
        if (extraType.isEmpty()) extraType = "work";
        
        PhoneNumber pn2; pn2.type = extraType; pn2.number = extraPhone;
        c.phones.append(pn2);
    }
    
    // Сохраняем
    if (storageType == "db") {
        dbStorage->add(c);
    } else {
        contacts.append(c);
        fileStorage.save(contacts, "contacts.txt");
    }
    loadData();
    QMessageBox::information(this, "Успех", "Контакт добавлен!");
}

void MainWindow::deleteContact() {
    QModelIndex idx = tableView->currentIndex();
    if (!idx.isValid()) { QMessageBox::warning(this, "Ошибка", "Выберите контакт"); return; }
    int row = idx.row();
    if (row < 0 || row >= contacts.size()) return;
    int id = contacts[row].id;
    if (storageType == "db") dbStorage->remove(id);
    else { contacts.removeAt(row); fileStorage.save(contacts, "contacts.txt"); }
    loadData();
}

void MainWindow::editContact() {
    QModelIndex idx = tableView->currentIndex();
    if (!idx.isValid()) { QMessageBox::warning(this, "Ошибка", "Выберите контакт в таблице"); return; }
    int row = idx.row();
    if (row < 0 || row >= contacts.size()) return;
    
    Contact &c = contacts[row];
    
    QString fn = QInputDialog::getText(this, "Имя", "Имя:", QLineEdit::Normal, c.firstName);
    if (!fn.isEmpty() && Validator::validateName(fn)) c.firstName = fn;
    
    QString ln = QInputDialog::getText(this, "Фамилия", "Фамилия:", QLineEdit::Normal, c.lastName);
    if (!ln.isEmpty() && Validator::validateName(ln)) c.lastName = ln;
    
    QString mn = QInputDialog::getText(this, "Отчество", "Отчество:", QLineEdit::Normal, c.middleName);
    if (!mn.isEmpty() && Validator::validateName(mn)) c.middleName = mn;
    else if (mn.isEmpty()) c.middleName = "";
    
    QString email = QInputDialog::getText(this, "Email", "Email:", QLineEdit::Normal, c.email);
    if (!email.isEmpty() && Validator::validateEmail(email)) c.email = email;
    
    QString addr = QInputDialog::getText(this, "Адрес", "Адрес:", QLineEdit::Normal, c.address);
    if (!addr.isEmpty()) c.address = addr;
    
    QString dateStr = QInputDialog::getText(this, "Дата рождения", "Дата (ГГГГ-ММ-ДД):", QLineEdit::Normal, c.birthDate.toString("yyyy-MM-dd"));
    QDate newDate = QDate::fromString(dateStr, "yyyy-MM-dd");
    if (Validator::validateDate(newDate)) c.birthDate = newDate;
    
    // Редактирование телефонов: сначала удаляем все старые, потом добавляем новые
    c.phones.clear();
    
    while (QMessageBox::question(this, "Телефоны", 
            "Добавить телефонный номер?", 
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        
        QString phone = QInputDialog::getText(this, "Телефон", "Номер телефона:");
        if (!Validator::validatePhone(phone)) { 
            QMessageBox::warning(this, "Ошибка", "Некорректный телефон"); 
            continue; 
        }
        QString type = QInputDialog::getText(this, "Тип", "Тип (work/home/service):");
        if (type.isEmpty()) type = "work";
        
        PhoneNumber pn; pn.type = type; pn.number = phone;
        c.phones.append(pn);
    }
    
    if (c.phones.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "У контакта должен быть хотя бы 1 номер телефона!");
        loadData(); // отменяем изменения
        return;
    }
    
    // Сохраняем
    if (storageType == "db") {
        dbStorage->update(c);
    } else {
        fileStorage.save(contacts, "contacts.txt");
    }
    loadData();
    QMessageBox::information(this, "Успех", "Контакт обновлён!");
}

void MainWindow::searchContacts() {
    QString query = searchEdit->text().toLower();
    if (query.isEmpty()) { refreshTable(); return; }
    model->removeRows(0, model->rowCount());
    for (const Contact &c : contacts) {
        if (c.firstName.toLower().contains(query) || c.lastName.toLower().contains(query) ||
            c.middleName.toLower().contains(query) || c.email.toLower().contains(query) ||
            c.address.toLower().contains(query)) {
            QString phones;
            for (const PhoneNumber &p : c.phones) phones += p.type + ": " + p.number + "\n";
            QList<QStandardItem*> row;
            row << new QStandardItem(QString::number(c.id))
                << new QStandardItem(c.lastName)
                << new QStandardItem(c.firstName)
                << new QStandardItem(c.middleName)
                << new QStandardItem(c.email)
                << new QStandardItem(c.birthDate.toString("dd.MM.yyyy"))
                << new QStandardItem(c.address)
                << new QStandardItem(phones);
            model->appendRow(row);
        }
    }
}