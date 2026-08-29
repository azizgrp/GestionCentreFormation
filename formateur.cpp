#include "formateur.h"
#include <QVariant>
#include <QPrinter>
#include <QTextDocument>
#include <QFile>
#include <QTextStream>
#include <utility>
#include <QDebug>

Formateur::Formateur()
{
    id = 0;
    cin = "";
    nom = "";
    prenom = "";
    email = "";
    telephone = "";
    specialite = "";
    statut = "ACTIF";
}

Formateur::Formateur(int id, QString cin, QString nom, QString prenom, QString email, QString telephone, QString specialite, QString statut)
{
    this->id = id;
    this->cin = cin;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->telephone = telephone;
    this->specialite = specialite;
    this->statut = statut;
}

Formateur::Formateur(QString cin, QString nom, QString prenom, QString email, QString telephone, QString specialite, QString statut)
{
    this->id = 0;
    this->cin = cin;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->telephone = telephone;
    this->specialite = specialite;
    this->statut = statut;
}

bool Formateur::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO formateurs (cin, nom, prenom, email, telephone, specialite, statut) "
                  "VALUES (:cin, :nom, :prenom, :email, :telephone, :specialite, :statut)");
    query.bindValue(":cin", cin);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":telephone", telephone);
    query.bindValue(":specialite", specialite);
    query.bindValue(":statut", statut);
    return query.exec();
}

bool Formateur::modifier(int id)
{
    QSqlQuery query;
    query.prepare("UPDATE formateurs SET cin = :cin, nom = :nom, prenom = :prenom, "
                  "email = :email, telephone = :telephone, specialite = :specialite, statut = :statut "
                  "WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":cin", cin);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":telephone", telephone);
    query.bindValue(":specialite", specialite);
    query.bindValue(":statut", statut);
    return query.exec();
}

bool Formateur::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM formateurs WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* Formateur::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs ORDER BY id DESC");
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "CIN");
    model->setHeaderData(2, Qt::Horizontal, "Nom");
    model->setHeaderData(3, Qt::Horizontal, "Prénom");
    model->setHeaderData(4, Qt::Horizontal, "Email");
    model->setHeaderData(5, Qt::Horizontal, "Téléphone");
    model->setHeaderData(6, Qt::Horizontal, "Spécialité");
    model->setHeaderData(7, Qt::Horizontal, "Statut");
    return model;
}

QSqlQueryModel* Formateur::rechercher(const QString &valeur, const QString &critere)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;
    QString valPattern = "%" + valeur + "%";

    if (critere == "Nom") {
        query.prepare("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs WHERE nom LIKE :val ORDER BY id DESC");
    } else if (critere == "Prénom") {
        query.prepare("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs WHERE prenom LIKE :val ORDER BY id DESC");
    } else if (critere == "Téléphone") {
        query.prepare("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs WHERE telephone LIKE :val ORDER BY id DESC");
    } else {
        query.prepare("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs "
                      "WHERE nom LIKE :val OR prenom LIKE :val OR telephone LIKE :val OR email LIKE :val OR specialite LIKE :val "
                      "ORDER BY id DESC");
    }

    query.bindValue(":val", valPattern);
    query.exec();
    model->setQuery(std::move(query));

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "CIN");
    model->setHeaderData(2, Qt::Horizontal, "Nom");
    model->setHeaderData(3, Qt::Horizontal, "Prénom");
    model->setHeaderData(4, Qt::Horizontal, "Email");
    model->setHeaderData(5, Qt::Horizontal, "Téléphone");
    model->setHeaderData(6, Qt::Horizontal, "Spécialité");
    model->setHeaderData(7, Qt::Horizontal, "Statut");
    return model;
}

QSqlQueryModel* Formateur::trier(const QString &critere, const QString &ordre)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QString column = "id";
    if (critere == "Nom") column = "nom";
    else if (critere == "Prénom") column = "prenom";
    else if (critere == "Spécialité") column = "specialite";
    else if (critere == "Statut") column = "statut";

    QString dir = (ordre.toUpper() == "DESC") ? "DESC" : "ASC";
    QString sql = QString("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs ORDER BY %1 %2")
                      .arg(column, dir);

    model->setQuery(sql);
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "CIN");
    model->setHeaderData(2, Qt::Horizontal, "Nom");
    model->setHeaderData(3, Qt::Horizontal, "Prénom");
    model->setHeaderData(4, Qt::Horizontal, "Email");
    model->setHeaderData(5, Qt::Horizontal, "Téléphone");
    model->setHeaderData(6, Qt::Horizontal, "Spécialité");
    model->setHeaderData(7, Qt::Horizontal, "Statut");
    return model;
}

QMap<QString, int> Formateur::obtenirStatistiquesParSpecialite()
{
    QMap<QString, int> stats;
    QSqlQuery query("SELECT specialite, COUNT(*) FROM formateurs GROUP BY specialite");
    while (query.next()) {
        stats.insert(query.value(0).toString(), query.value(1).toInt());
    }
    return stats;
}

bool Formateur::exporterPDF(const QString &filePath)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QString html = "<html><head><style>"
                   "h1 { text-align: center; color: #2c3e50; font-family: sans-serif; }"
                   "table { width: 100%; border-collapse: collapse; margin-top: 20px; font-family: sans-serif; }"
                   "th { background-color: #2f3640; color: white; padding: 8px; border: 1px solid #ddd; }"
                   "td { padding: 8px; border: 1px solid #ddd; text-align: center; }"
                   "tr:nth-child(even) { background-color: #f2f2f2; }"
                   "</style></head><body>";
    html += "<h1>Liste Officielle des Formateurs - Centre de Formation</h1>";
    html += "<table><thead><tr>"
            "<th>ID</th><th>CIN</th><th>Nom</th><th>Prénom</th><th>Email</th><th>Téléphone</th><th>Spécialité</th><th>Statut</th>"
            "</tr></thead><tbody>";

    QSqlQuery query("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs ORDER BY id ASC");
    while (query.next()) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td><td>%8</td></tr>")
                    .arg(query.value(0).toString())
                    .arg(query.value(1).toString())
                    .arg(query.value(2).toString())
                    .arg(query.value(3).toString())
                    .arg(query.value(4).toString())
                    .arg(query.value(5).toString())
                    .arg(query.value(6).toString())
                    .arg(query.value(7).toString());
    }
    html += "</tbody></table></body></html>";

    doc.setHtml(html);
    doc.print(&printer);
    return true;
}

bool Formateur::exporterCSV(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    out << "ID;CIN;Nom;Prenom;Email;Telephone;Specialite;Statut\n";

    QSqlQuery query("SELECT id, cin, nom, prenom, email, telephone, specialite, statut FROM formateurs ORDER BY id ASC");
    while (query.next()) {
        out << query.value(0).toString() << ";"
            << query.value(1).toString() << ";"
            << query.value(2).toString() << ";"
            << query.value(3).toString() << ";"
            << query.value(4).toString() << ";"
            << query.value(5).toString() << ";"
            << query.value(6).toString() << ";"
            << query.value(7).toString() << "\n";
    }

    file.close();
    return true;
}

bool Formateur::genererBadgePDF(const QString &filePath, const Formateur &f)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QString html = QString(
        "<html><head><style>"
        "body { font-family: 'Helvetica Neue', Arial, sans-serif; background-color: #f4f6f9; padding: 20px; }"
        ".badge-card { border: 2px solid #00b894; border-radius: 16px; width: 380px; margin: 30px auto; background: #ffffff; box-shadow: 0 10px 25px rgba(0,0,0,0.1); overflow: hidden; }"
        ".header { background: linear-gradient(135deg, #00b894, #0984e3); color: #ffffff; padding: 15px; text-align: center; font-weight: bold; font-size: 16px; letter-spacing: 1px; }"
        ".subheader { font-size: 11px; text-transform: uppercase; color: #dfe6e9; margin-top: 3px; }"
        ".photo-box { width: 80px; height: 80px; margin: 15px auto 5px auto; border-radius: 50%; background-color: #f1f2f6; border: 3px solid #00b894; text-align: center; line-height: 80px; font-size: 32px; color: #0984e3; font-weight: bold; }"
        ".name { text-align: center; color: #2d3436; font-size: 18px; font-weight: bold; margin-top: 5px; }"
        ".role { text-align: center; color: #00b894; font-size: 13px; font-weight: bold; text-transform: uppercase; margin-bottom: 15px; }"
        ".details { padding: 0 25px 15px 25px; font-size: 13px; color: #636e72; line-height: 1.8; border-top: 1px solid #f1f2f6; padding-top: 10px; }"
        ".details b { color: #2d3436; }"
        ".barcode { text-align: center; padding: 10px; background-color: #fafafa; border-top: 1px dashed #b2bec3; font-family: monospace; font-size: 14px; letter-spacing: 4px; color: #2d3436; }"
        ".footer { text-align: center; padding: 8px; font-size: 10px; color: #b2bec3; background-color: #2d3436; color: #ffffff; }"
        "</style></head><body>"
        "<div class='badge-card'>"
        "<div class='header'>REPUBLIQUE TUNISIENNE<div class='subheader'>CENTRE DE FORMATION PROFESSIONNELLE</div></div>"
        "<div class='photo-box'>%1</div>"
        "<div class='name'>%2 %3</div>"
        "<div class='role'>Formateur Spécialisé</div>"
        "<div class='details'>"
        "<b>N° CIN :</b> %4<br/>"
        "<b>Spécialité :</b> %5<br/>"
        "<b>Email :</b> %6<br/>"
        "<b>Téléphone :</b> %7<br/>"
        "<b>Statut Actuel :</b> <span style='color: #00b894; font-weight: bold;'>%8</span>"
        "</div>"
        "<div class='barcode'>|||| ||| ||||| ||| || ||||</div>"
        "<div class='footer'>CARTE D'ENSEIGNANT OFFICIELLE - ANNÉE 2026</div>"
        "</div></body></html>"
    ).arg(f.getNom().left(1).toUpper(), f.getPrenom(), f.getNom(), f.getCin(), f.getSpecialite(), f.getEmail(), f.getTelephone(), f.getStatut());

    doc.setHtml(html);
    doc.print(&printer);
    return true;
}
