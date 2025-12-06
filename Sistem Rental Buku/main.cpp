#include <QApplication>
#include <QFile>
#include <QString>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Load QSS theme from resource
    QFile file(":/style.qss");
    if (file.open(QFile::ReadOnly)) {
        QString qss = QString::fromUtf8(file.readAll());
        a.setStyleSheet(qss);
    }

    MainWindow w;
    w.show();
    return a.exec();
}
