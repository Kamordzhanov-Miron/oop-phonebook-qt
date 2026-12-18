#include "MainWindow.h"
#include <QApplication>
#include <QSettings>
#include <QDebug>
#include <QDir>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
  
    QString configPath = QDir::currentPath() + "/config.ini";
    
    if (!QFile::exists(configPath)) {
        configPath = "../task2-qt/config.ini";
    }

    QSettings settings(configPath, QSettings::IniFormat);
    QString storageType = settings.value("Storage/type", "file").toString();
    
    qDebug() << "Config path:" << configPath;
    qDebug() << "Storage type:" << storageType;
    
    MainWindow w(storageType);
    w.resize(1000, 700);
    w.show();
    
    return a.exec();
}