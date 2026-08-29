#include "cours.h"
#include <QVariant>
#include <QPrinter>
#include <QTextDocument>
#include <utility>

Cours::Cours()
{
    id = 0;
    code = "";
    intitule = "";
    domaine = "";
    duree = 0;
    prix = 0.0;
    statut = "PLANIFIE";
}

Cours::Cours(int id, QString code, QString intitule, QString domaine, int duree, double prix, QString statut)
{
    this->id = id;
    this->code = code;
    this->intitule = intitule;
    this->domaine = domaine;
    this->duree = duree;
    this->prix = prix;
    this->statut = statut;
}

Cours::Cours(QString code, QString intitule, QString domaine, int duree, double prix, QString statut)
{
    this->id = 0;
    this->code = code;
    this->intitule = intitule;
    this->domaine = domaine;
    this->duree = duree;
    this->prix = prix;
    this->statut = statut;
}

bool Cours::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO cours (code, intitule, domaine, duree, prix, statut) "
                  "VALUES (:code, :intitule, :domaine, :duree, :prix, :statut)");
    query.bindValue(":code", code);
    query.bindValue(":intitule", intitule);
    query.bindValue(":domaine", domaine);
    query.bindValue(":duree", duree);
    query.bindValue(":prix", prix);
    query.bindValue(":statut", statut);
    return query.exec();
}

bool Cours::modifier(int id)
{
    QSqlQuery query;
    query.prepare("UPDATE cours SET code = :code, intitule = :intitule, domaine = :domaine, "
                  "duree = :duree, prix = :prix, statut = :statut WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":code", code);
    query.bindValue(":intitule", intitule);
    query.bindValue(":domaine", domaine);
    query.bindValue(":duree", duree);
    query.bindValue(":prix", prix);
    query.bindValue(":statut", statut);
    return query.exec();
}

bool Cours::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM cours WHERE id = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* Cours::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours ORDER BY id DESC");
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Code");
    model->setHeaderData(2, Qt::Horizontal, "Intitulé");
    model->setHeaderData(3, Qt::Horizontal, "Domaine");
    model->setHeaderData(4, Qt::Horizontal, "Durée (h)");
    model->setHeaderData(5, Qt::Horizontal, "Prix (TND)");
    model->setHeaderData(6, Qt::Horizontal, "Statut");
    return model;
}

QSqlQueryModel* Cours::rechercher(const QString &valeur, const QString &critere)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;
    QString valPattern = "%" + valeur + "%";

    if (critere == "Code") {
        query.prepare("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours WHERE code LIKE :val ORDER BY id DESC");
    } else if (critere == "Intitulé") {
        query.prepare("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours WHERE intitule LIKE :val ORDER BY id DESC");
    } else if (critere == "Domaine") {
        query.prepare("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours WHERE domaine LIKE :val ORDER BY id DESC");
    } else {
        query.prepare("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours "
                      "WHERE code LIKE :val OR intitule LIKE :val OR domaine LIKE :val OR statut LIKE :val "
                      "ORDER BY id DESC");
    }

    query.bindValue(":val", valPattern);
    query.exec();
    model->setQuery(std::move(query));

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Code");
    model->setHeaderData(2, Qt::Horizontal, "Intitulé");
    model->setHeaderData(3, Qt::Horizontal, "Domaine");
    model->setHeaderData(4, Qt::Horizontal, "Durée (h)");
    model->setHeaderData(5, Qt::Horizontal, "Prix (TND)");
    model->setHeaderData(6, Qt::Horizontal, "Statut");
    return model;
}

QSqlQueryModel* Cours::trier(const QString &critere, const QString &ordre)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QString column = "id";
    if (critere == "Intitulé") column = "intitule";
    else if (critere == "Domaine") column = "domaine";
    else if (critere == "Prix") column = "prix";
    else if (critere == "Durée") column = "duree";

    QString dir = (ordre.toUpper() == "DESC") ? "DESC" : "ASC";
    QString sql = QString("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours ORDER BY %1 %2")
                      .arg(column, dir);

    model->setQuery(sql);
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Code");
    model->setHeaderData(2, Qt::Horizontal, "Intitulé");
    model->setHeaderData(3, Qt::Horizontal, "Domaine");
    model->setHeaderData(4, Qt::Horizontal, "Durée (h)");
    model->setHeaderData(5, Qt::Horizontal, "Prix (TND)");
    model->setHeaderData(6, Qt::Horizontal, "Statut");
    return model;
}

QMap<QString, int> Cours::obtenirStatistiquesParDomaine()
{
    QMap<QString, int> stats;
    QSqlQuery query("SELECT domaine, COUNT(*) FROM cours GROUP BY domaine");
    while (query.next()) {
        stats.insert(query.value(0).toString(), query.value(1).toInt());
    }
    return stats;
}

bool Cours::exporterPDF(const QString &filePath)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QString html = "<html><head><style>"
                   "h1 { text-align: center; color: #27ae60; font-family: sans-serif; }"
                   "table { width: 100%; border-collapse: collapse; margin-top: 20px; font-family: sans-serif; }"
                   "th { background-color: #27ae60; color: white; padding: 8px; border: 1px solid #ddd; }"
                   "td { padding: 8px; border: 1px solid #ddd; text-align: center; }"
                   "tr:nth-child(even) { background-color: #f2f2f2; }"
                   "</style></head><body>";
    html += "<h1>Catalogue Officiel des Cours - Centre de Formation</h1>";
    html += "<table><thead><tr>"
            "<th>ID</th><th>Code</th><th>Intitulé</th><th>Domaine</th><th>Durée (h)</th><th>Prix (TND)</th><th>Statut</th>"
            "</tr></thead><tbody>";

    QSqlQuery query("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours ORDER BY id ASC");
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

#include <QFile>
#include <QTextStream>

bool Cours::exporterCSV(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    out << "ID;Code;Intitule;Domaine;Duree_Heures;Prix_TND;Statut\n";

    QSqlQuery query("SELECT id, code, intitule, domaine, duree, prix, statut FROM cours ORDER BY id ASC");
    while (query.next()) {
        out << query.value(0).toString() << ";"
            << query.value(1).toString() << ";"
            << query.value(2).toString() << ";"
            << query.value(3).toString() << ";"
            << query.value(4).toString() << ";"
            << query.value(5).toString() << ";"
            << query.value(6).toString() << "\n";
    }

    file.close();
    return true;
}

bool Cours::genererCertificatPDF(const QString &filePath, const Cours &c, const QString &nomEtudiant)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QString html = QString(
        "<html><head><style>"
        "body { font-family: 'Georgia', serif; background-color: #ffffff; padding: 20px; }"
        ".cert-border { border: 12px double #d4af37; padding: 30px; text-align: center; background: #fffcf5; border-radius: 8px; box-shadow: 0 0 20px rgba(0,0,0,0.05); }"
        ".title-main { color: #1a252f; font-size: 26px; letter-spacing: 3px; font-weight: bold; text-transform: uppercase; margin-bottom: 5px; }"
        ".title-sub { color: #d4af37; font-size: 16px; letter-spacing: 2px; text-transform: uppercase; margin-bottom: 25px; border-bottom: 2px solid #d4af37; display: inline-block; padding-bottom: 5px; }"
        ".cert-text { font-size: 15px; color: #4a4a4a; margin: 15px 0; font-style: italic; }"
        ".student-name { font-size: 28px; font-weight: bold; color: #2c3e50; text-decoration: underline; margin: 20px 0; font-family: 'Times New Roman', serif; }"
        ".course-box { background-color: #ffffff; border: 1px solid #e2e8f0; padding: 15px; margin: 20px auto; width: 80%; border-radius: 6px; }"
        ".course-title { font-size: 20px; font-weight: bold; color: #27ae60; }"
        ".details { font-size: 13px; color: #7f8c8d; margin-top: 5px; }"
        ".seal { float: right; margin-top: 30px; border: 3px solid #d4af37; width: 90px; height: 90px; border-radius: 50%; line-height: 90px; font-size: 11px; font-weight: bold; color: #d4af37; text-align: center; font-family: sans-serif; }"
        ".footer { margin-top: 40px; text-align: left; font-size: 12px; color: #7f8c8d; border-top: 1px solid #e2e8f0; padding-top: 10px; }"
        "</style></head><body>"
        "<div class='cert-border'>"
        "<div class='seal'>SCEAU OFFICIEL</div>"
        "<div class='title-main'>REPUBLIQUE TUNISIENNE</div>"
        "<div class='title-sub'>ATTESTATION DE SUCCÈS & CERTIFICAT DE QUALIFICATION</div>"
        "<p class='cert-text'>Le Conseil d'Évaluation du Centre de Formation certifie que :</p>"
        "<div class='student-name'>%1</div>"
        "<p class='cert-text'>a accompli avec succès les exigences académiques du programme d'enseignement :</p>"
        "<div class='course-box'>"
        "<div class='course-title'>%2</div>"
        "<div class='details'><b>Code du Cours :</b> %3 &nbsp;|&nbsp; <b>Domaine :</b> %4 &nbsp;|&nbsp; <b>Volume Horaire :</b> %5 Heures</div>"
        "</div>"
        "<div class='footer'>Délivré à Tunis le 17 Août 2026<br/><b>Le Directeur du Centre de Formation</b></div>"
        "</div></body></html>"
    ).arg(nomEtudiant.isEmpty() ? "Nom & Prénom du Bénéficiaire" : nomEtudiant, c.getIntitule(), c.getCode(), c.getDomaine(), QString::number(c.getDuree()));

    doc.setHtml(html);
    doc.print(&printer);
    return true;
}
