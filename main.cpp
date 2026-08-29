#include "mainwindow.h"
#include "login.h"
#include "connection.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "GestionCentreFormation_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    // 1. Initialiser la connexion à la base de données Oracle (Source_Oracle) / SQLite
    Connection c;
    c.createconnect();

    // 2. Afficher la fenêtre d'authentification moderne
    Login loginDialog;
    if (loginDialog.exec() == QDialog::Accepted) {
        // Si l'utilisateur est authentifié avec succès, ouvrir l'application principale
        MainWindow w;
        w.show();
        return QApplication::exec();
    }

    // Si l'utilisateur clique sur Quitter ou ferme la fenêtre de login, fermer proprement l'application
    return 0;
}
