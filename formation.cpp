#include "formation.h"
#include <QVariant>
#include <QPrinter>
#include <QTextDocument>

Formation::Formation()
{
    id = 0;
    intitule = "";
    domaine = "";
    duree = 0;
    prix = 0.0;
    statut = "OUVERTE";
}

Formation::Formation(int id, QString intitule, QString domaine, int duree, double prix, QString statut)
{
    this->id = id;
    this->intitule = intitule;
    this->domaine = domaine;
    this->duree = duree;
    this->prix = prix;
    this->statut = statut;
}

Formation::Formation(QString intitule, QString domaine, int duree, double prix, QString statut)
{
    this->id = 0;
    this->intitule = intitule;
    this->domaine = domaine;
    this->duree = duree;
    this->prix = prix;
    this->statut = statut;
}

bool Formation::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO formations (intitule, domaine, duree, prix, statut) "
                  "VALUES (:intitule, :domaine, :duree, :prix, :statut)");
    query.bindValue(":intitule", intitule);
    query.bindValue(":domaine", domaine);
    query.bindValue(":duree", duree);
    query.bindValue(":prix", prix);
    query.bindValue(":statut", statut);
    return query.exec();
}

bool Formation::modifier(int id)
{
    QSqlQuery query;
    query.prepare("UPDATE formations SET intitule = :intitule, domaine = :domaine, "
                  "duree = :duree, prix = :prix, statut = :statut WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":intitule", intitule);
    query.bindValue(":domaine", domaine);
    query.bindValue(":duree", duree);
    query.bindValue(":prix", prix);
    query.bindValue(":statut", statut);
    return query.exec();
}

bool Formation::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM formations WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* Formation::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT id, intitule, domaine, duree, prix, statut FROM formations ORDER BY id DESC");
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Intitulé");
    model->setHeaderData(2, Qt::Horizontal, "Domaine");
    model->setHeaderData(3, Qt::Horizontal, "Durée (h)");
    model->setHeaderData(4, Qt::Horizontal, "Prix (TND)");
    model->setHeaderData(5, Qt::Horizontal, "Statut");
    return model;
}

#include <utility>

QSqlQueryModel* Formation::rechercher(const QString &valeur)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;
    query.prepare("SELECT id, intitule, domaine, duree, prix, statut FROM formations "
                  "WHERE intitule LIKE :val OR domaine LIKE :val OR statut LIKE :val "
                  "ORDER BY id DESC");
    query.bindValue(":val", "%" + valeur + "%");
    query.exec();
    model->setQuery(std::move(query));
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Intitulé");
    model->setHeaderData(2, Qt::Horizontal, "Domaine");
    model->setHeaderData(3, Qt::Horizontal, "Durée (h)");
    model->setHeaderData(4, Qt::Horizontal, "Prix (TND)");
    model->setHeaderData(5, Qt::Horizontal, "Statut");
    return model;
}

QSqlQueryModel* Formation::trier(const QString &critere, const QString &ordre)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QString column = "id";
    if (critere == "Intitulé") column = "intitule";
    else if (critere == "Domaine") column = "domaine";
    else if (critere == "Durée") column = "duree";
    else if (critere == "Prix") column = "prix";

    QString dir = (ordre.toUpper() == "DESC") ? "DESC" : "ASC";
    QString sql = QString("SELECT id, intitule, domaine, duree, prix, statut FROM formations ORDER BY %1 %2")
                      .arg(column, dir);

    model->setQuery(sql);
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Intitulé");
    model->setHeaderData(2, Qt::Horizontal, "Domaine");
    model->setHeaderData(3, Qt::Horizontal, "Durée (h)");
    model->setHeaderData(4, Qt::Horizontal, "Prix (TND)");
    model->setHeaderData(5, Qt::Horizontal, "Statut");
    return model;
}

bool Formation::exporterPDF(const QString &filePath)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QString html = "<html><head><style>"
                   "h1 { text-align: center; color: #2c3e50; font-family: sans-serif; }"
                   "table { width: 100%; border-collapse: collapse; margin-top: 20px; font-family: sans-serif; }"
                   "th { background-color: #27ae60; color: white; padding: 8px; border: 1px solid #ddd; }"
                   "td { padding: 8px; border: 1px solid #ddd; text-align: center; }"
                   "tr:nth-child(even) { background-color: #f2f2f2; }"
                   "</style></head><body>";
    html += "<h1>Catalogue des Formations - Centre de Formation</h1>";
    html += "<table><thead><tr>"
            "<th>ID</th><th>Intitulé</th><th>Domaine</th><th>Durée (h)</th><th>Prix (TND)</th><th>Statut</th>"
            "</tr></thead><tbody>";

    QSqlQuery query("SELECT id, intitule, domaine, duree, prix, statut FROM formations ORDER BY id ASC");
    while (query.next()) {
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td></tr>")
                    .arg(query.value(0).toString())
                    .arg(query.value(1).toString())
                    .arg(query.value(2).toString())
                    .arg(query.value(3).toString())
                    .arg(query.value(4).toString())
                    .arg(query.value(5).toString());
    }
    html += "</tbody></table></body></html>";

    doc.setHtml(html);
    doc.print(&printer);
    return true;
}
