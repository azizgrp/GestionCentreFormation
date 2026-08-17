#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>

#include "connection/connection.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Connection& connection = Connection::instance();
    if (!connection.open()) {
        QMessageBox::critical(
            nullptr,
            "Erreur de connexion",
            "Impossible de se connecter à Oracle :\n" + connection.lastError());
        return 1;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
