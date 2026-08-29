#include "login.h"
#include "ui_login.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
    , usernameConnecte("")
{
    ui->setupUi(this);

    // Supprimer les bordures standards de la boîte de dialogue pour un look moderne ou garder la barre de titre
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

    // Permettre la validation par la touche Entrée
    connect(ui->txtUsername, &QLineEdit::returnPressed, this, &Login::on_btnConnexion_clicked);
    connect(ui->txtPassword, &QLineEdit::returnPressed, this, &Login::on_btnConnexion_clicked);

    // Initialisation du message d'erreur
    ui->lblError->clear();
}

Login::~Login()
{
    delete ui;
}

QString Login::getUsernameConnecte() const
{
    return usernameConnecte;
}

void Login::on_chkShowPassword_toggled(bool checked)
{
    if (checked) {
        ui->txtPassword->setEchoMode(QLineEdit::Normal);
    } else {
        ui->txtPassword->setEchoMode(QLineEdit::Password);
    }
}

bool Login::authentifier(const QString &user, const QString &pass)
{
    // 1. Identifiants administrateurs par défaut intégrés
    if ((user == "admin" && pass == "admin") ||
        (user == "esprit" && pass == "esprit") ||
        (user == "root" && pass == "root") ||
        (user == "direction" && pass == "123456")) {
        return true;
    }

    // 2. Vérification dynamique dans la base de données Oracle / SQLite si table comptes / utilisateurs existe
    QSqlQuery query;
    query.prepare("SELECT password FROM comptes WHERE username = :u");
    query.bindValue(":u", user);
    if (query.exec() && query.next()) {
        if (query.value(0).toString() == pass) {
            return true;
        }
    }

    // Vérification également dans la table formateurs avec email comme identifiant et CIN comme mot de passe
    QSqlQuery queryFormateur;
    queryFormateur.prepare("SELECT cin FROM formateurs WHERE email = :email");
    queryFormateur.bindValue(":email", user);
    if (queryFormateur.exec() && queryFormateur.next()) {
        if (queryFormateur.value(0).toString() == pass) {
            return true;
        }
    }

    return false;
}

void Login::on_btnConnexion_clicked()
{
    QString user = ui->txtUsername->text().trimmed();
    QString pass = ui->txtPassword->text().trimmed();

    if (user.isEmpty()) {
        ui->lblError->setText("⚠️ Veuillez saisir votre identifiant.");
        ui->txtUsername->setFocus();
        return;
    }

    if (pass.isEmpty()) {
        ui->lblError->setText("⚠️ Veuillez saisir votre mot de passe.");
        ui->txtPassword->setFocus();
        return;
    }

    if (authentifier(user, pass)) {
        usernameConnecte = user;
        ui->lblError->setStyleSheet("color: #00b894; font-weight: bold; font-size: 13px;");
        ui->lblError->setText("✅ Connexion réussie ! Redirection...");
        accept(); // Ferme le dialogue avec statut Accepted
    } else {
        ui->lblError->setStyleSheet("color: #ff7675; font-weight: bold; font-size: 12px;");
        ui->lblError->setText("❌ Identifiant ou mot de passe incorrect !");
        ui->txtPassword->clear();
        ui->txtPassword->setFocus();
    }
}

void Login::on_btnQuitter_clicked()
{
    reject(); // Ferme le dialogue et quitte
}
