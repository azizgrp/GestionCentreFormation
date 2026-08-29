#include "stagiaire.h"
#include <QVariant>
#include <QPrinter>
#include <QTextDocument>
#include <QDate>
#include <QDebug>

Stagiaire::Stagiaire()
{
    id = 0;
    nom = "";
    prenom = "";
    email = "";
    telephone = "";
    dateNaissance = QDate::currentDate();
    statut = "ACTIF";
}

Stagiaire::Stagiaire(int id, QString nom, QString prenom, QString email, QString telephone, QDate dateNaissance, QString statut)
{
    this->id = id;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->telephone = telephone;
    this->dateNaissance = dateNaissance;
    this->statut = statut;
}

Stagiaire::Stagiaire(QString nom, QString prenom, QString email, QString telephone, QDate dateNaissance, QString statut)
{
    this->id = 0;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->telephone = telephone;
    this->dateNaissance = dateNaissance;
    this->statut = statut;
}

bool Stagiaire::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO stagiaires (nom, prenom, email, telephone, date_naissance, statut) "
                  "VALUES (:nom, :prenom, :email, :telephone, :date_naissance, :statut)");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":telephone", telephone);
    query.bindValue(":date_naissance", dateNaissance.toString("dd/MM/yyyy"));
    query.bindValue(":statut", statut);

    return query.exec();
}

bool Stagiaire::modifier(int id)
{
    QSqlQuery query;
    query.prepare("UPDATE stagiaires SET nom = :nom, prenom = :prenom, email = :email, "
                  "telephone = :telephone, date_naissance = :date_naissance, statut = :statut "
                  "WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":telephone", telephone);
    query.bindValue(":date_naissance", dateNaissance.toString("dd/MM/yyyy"));
    query.bindValue(":statut", statut);

    return query.exec();
}

bool Stagiaire::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM stagiaires WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* Stagiaire::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT id, nom, prenom, email, telephone, date_naissance, statut FROM stagiaires ORDER BY id DESC");
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Prénom");
    model->setHeaderData(3, Qt::Horizontal, "Email");
    model->setHeaderData(4, Qt::Horizontal, "Téléphone");
    model->setHeaderData(5, Qt::Horizontal, "Date naissance");
    model->setHeaderData(6, Qt::Horizontal, "Statut");
    return model;
}

#include <utility>

QSqlQueryModel* Stagiaire::rechercher(const QString &valeur)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;
    query.prepare("SELECT id, nom, prenom, email, telephone, date_naissance, statut FROM stagiaires "
                  "WHERE nom LIKE :val OR prenom LIKE :val OR email LIKE :val OR telephone LIKE :val OR statut LIKE :val "
                  "ORDER BY id DESC");
    query.bindValue(":val", "%" + valeur + "%");
    query.exec();
    model->setQuery(std::move(query));
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Prénom");
    model->setHeaderData(3, Qt::Horizontal, "Email");
    model->setHeaderData(4, Qt::Horizontal, "Téléphone");
    model->setHeaderData(5, Qt::Horizontal, "Date naissance");
    model->setHeaderData(6, Qt::Horizontal, "Statut");
    return model;
}

QSqlQueryModel* Stagiaire::trier(const QString &critere, const QString &ordre)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QString column = "id";
    if (critere == "Nom") column = "nom";
    else if (critere == "Prénom") column = "prenom";
    else if (critere == "Date naissance") column = "date_naissance";
    else if (critere == "Statut") column = "statut";

    QString dir = (ordre.toUpper() == "DESC") ? "DESC" : "ASC";

    QString sql = QString("SELECT id, nom, prenom, email, telephone, date_naissance, statut FROM stagiaires ORDER BY %1 %2")
                      .arg(column, dir);

    model->setQuery(sql);
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Prénom");
    model->setHeaderData(3, Qt::Horizontal, "Email");
    model->setHeaderData(4, Qt::Horizontal, "Téléphone");
    model->setHeaderData(5, Qt::Horizontal, "Date naissance");
    model->setHeaderData(6, Qt::Horizontal, "Statut");
    return model;
}

QMap<QString, int> Stagiaire::obtenirStatistiquesParStatut()
{
    QMap<QString, int> stats;
    QSqlQuery query("SELECT statut, COUNT(*) FROM stagiaires GROUP BY statut");
    while (query.next()) {
        stats.insert(query.value(0).toString(), query.value(1).toInt());
    }
    return stats;
}

bool Stagiaire::exporterPDF(const QString &filePath)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QString html = "<html><head><style>"
                   "h1 { text-align: center; color: #2c3e50; font-family: sans-serif; }"
                   "table { width: 100%; border-collapse: collapse; margin-top: 20px; font-family: sans-serif; }"
                   "th { background-color: #34495e; color: white; padding: 8px; border: 1px solid #ddd; }"
                   "td { padding: 8px; border: 1px solid #ddd; text-align: center; }"
                   "tr:nth-child(even) { background-color: #f2f2f2; }"
                   "</style></head><body>";
    html += "<h1>Liste des Stagiaires - Centre de Formation</h1>";
    html += "<table><thead><tr>"
            "<th>ID</th><th>Nom</th><th>Prénom</th><th>Email</th><th>Téléphone</th><th>Date Naissance</th><th>Statut</th>"
            "</tr></thead><tbody>";

    QSqlQuery query("SELECT id, nom, prenom, email, telephone, date_naissance, statut FROM stagiaires ORDER BY id ASC");
    while (query.next()) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td></tr>")
                    .arg(query.value(0).toString())
                    .arg(query.value(1).toString())
                    .arg(query.value(2).toString())
                    .arg(query.value(3).toString())
                    .arg(query.value(4).toString())
                    .arg(query.value(5).toString())
                    .arg(query.value(6).toString());
    }
    html += "</tbody></table></body></html>";

    doc.setHtml(html);
    doc.print(&printer);
    return true;
}
