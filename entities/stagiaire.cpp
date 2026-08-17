#include "stagiaire.h"

#include "../connection/connection.h"

#include <QRegularExpression>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

namespace {

QString buildOrderClause(const StagiaireTri& criteres)
{
    QStringList parts;
    if (criteres.parNom) {
        parts << "NOM";
    }
    if (criteres.parPrenom) {
        parts << "PRENOM";
    }
    if (criteres.parDateNaissance) {
        parts << "DATE_NAISS";
    }

    if (parts.isEmpty()) {
        parts << "NOM";
    }

    const QString direction = criteres.croissant ? "ASC" : "DESC";
    for (int i = 0; i < parts.size(); ++i) {
        parts[i] += " " + direction;
    }

    return parts.join(", ");
}

Stagiaire mapStagiaire(const QSqlQuery& query)
{
    Stagiaire stagiaire;
    stagiaire.id = query.value("ID_STAGIAIRE").toInt();
    stagiaire.nom = query.value("NOM").toString();
    stagiaire.prenom = query.value("PRENOM").toString();
    stagiaire.email = query.value("EMAIL").toString();
    stagiaire.telephone = query.value("TELEPHONE").toString();
    stagiaire.dateNaissance = query.value("DATE_NAISS").toDate();
    stagiaire.statut = query.value("STATUT").toString();
    return stagiaire;
}

} // namespace

bool StagiaireService::valider(const Stagiaire& stagiaire, QString* error)
{
    if (stagiaire.nom.trimmed().isEmpty()) {
        if (error) {
            *error = "Le nom est obligatoire.";
        }
        return false;
    }

    if (stagiaire.prenom.trimmed().isEmpty()) {
        if (error) {
            *error = "Le prénom est obligatoire.";
        }
        return false;
    }

    static const QRegularExpression emailRegex(R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)");
    if (!emailRegex.match(stagiaire.email.trimmed()).hasMatch()) {
        if (error) {
            *error = "L'adresse e-mail est invalide.";
        }
        return false;
    }

    if (!stagiaire.dateNaissance.isValid()) {
        if (error) {
            *error = "La date de naissance est invalide.";
        }
        return false;
    }

    if (stagiaire.statut != "ACTIF" && stagiaire.statut != "INACTIF" && stagiaire.statut != "DIPLOME") {
        if (error) {
            *error = "Le statut doit être ACTIF, INACTIF ou DIPLOME.";
        }
        return false;
    }

    return true;
}

bool StagiaireService::ajouter(const Stagiaire& stagiaire, QString* error)
{
    QString validationError;
    if (!valider(stagiaire, &validationError)) {
        if (error) {
            *error = validationError;
        }
        return false;
    }

    QSqlQuery query(Connection::instance().database());
    query.prepare(
        "INSERT INTO STAGIAIRE (NOM, PRENOM, EMAIL, TELEPHONE, DATE_NAISS, STATUT) "
        "VALUES (:nom, :prenom, :email, :telephone, :date_naiss, :statut)");

    query.bindValue(":nom", stagiaire.nom.trimmed());
    query.bindValue(":prenom", stagiaire.prenom.trimmed());
    query.bindValue(":email", stagiaire.email.trimmed());
    query.bindValue(":telephone", stagiaire.telephone.trimmed());
    query.bindValue(":date_naiss", stagiaire.dateNaissance);
    query.bindValue(":statut", stagiaire.statut);

    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }

    return true;
}

bool StagiaireService::modifier(const Stagiaire& stagiaire, QString* error)
{
    if (stagiaire.id <= 0) {
        if (error) {
            *error = "Identifiant stagiaire invalide.";
        }
        return false;
    }

    QString validationError;
    if (!valider(stagiaire, &validationError)) {
        if (error) {
            *error = validationError;
        }
        return false;
    }

    QSqlQuery query(Connection::instance().database());
    query.prepare(
        "UPDATE STAGIAIRE "
        "SET NOM = :nom, PRENOM = :prenom, EMAIL = :email, TELEPHONE = :telephone, "
        "DATE_NAISS = :date_naiss, STATUT = :statut "
        "WHERE ID_STAGIAIRE = :id");

    query.bindValue(":id", stagiaire.id);
    query.bindValue(":nom", stagiaire.nom.trimmed());
    query.bindValue(":prenom", stagiaire.prenom.trimmed());
    query.bindValue(":email", stagiaire.email.trimmed());
    query.bindValue(":telephone", stagiaire.telephone.trimmed());
    query.bindValue(":date_naiss", stagiaire.dateNaissance);
    query.bindValue(":statut", stagiaire.statut);

    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool StagiaireService::supprimer(int id, QString* error)
{
    if (id <= 0) {
        if (error) {
            *error = "Identifiant stagiaire invalide.";
        }
        return false;
    }

    QSqlQuery query(Connection::instance().database());
    query.prepare("DELETE FROM STAGIAIRE WHERE ID_STAGIAIRE = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }

    return query.numRowsAffected() > 0;
}

QList<Stagiaire> StagiaireService::afficher(QString* error) const
{
    QList<Stagiaire> resultat;
    QSqlQuery query(Connection::instance().database());

    if (!query.exec(
            "SELECT ID_STAGIAIRE, NOM, PRENOM, EMAIL, TELEPHONE, DATE_NAISS, STATUT "
            "FROM STAGIAIRE ORDER BY NOM, PRENOM")) {
        if (error) {
            *error = query.lastError().text();
        }
        return resultat;
    }

    while (query.next()) {
        resultat.append(mapStagiaire(query));
    }

    return resultat;
}

QList<Stagiaire> StagiaireService::rechercher(const StagiaireRecherche& criteres, QString* error) const
{
    QList<Stagiaire> resultat;
    QString sql =
        "SELECT ID_STAGIAIRE, NOM, PRENOM, EMAIL, TELEPHONE, DATE_NAISS, STATUT "
        "FROM STAGIAIRE WHERE 1 = 1";

    if (!criteres.nom.trimmed().isEmpty()) {
        sql += " AND UPPER(NOM) LIKE UPPER(:nom)";
    }
    if (!criteres.prenom.trimmed().isEmpty()) {
        sql += " AND UPPER(PRENOM) LIKE UPPER(:prenom)";
    }
    if (!criteres.statut.trimmed().isEmpty()) {
        sql += " AND STATUT = :statut";
    }
    if (criteres.ageMin > 0) {
        sql += " AND TRUNC(MONTHS_BETWEEN(SYSDATE, DATE_NAISS) / 12) >= :age_min";
    }
    if (criteres.ageMax > 0) {
        sql += " AND TRUNC(MONTHS_BETWEEN(SYSDATE, DATE_NAISS) / 12) <= :age_max";
    }

    sql += " ORDER BY NOM, PRENOM";

    QSqlQuery query(Connection::instance().database());
    query.prepare(sql);

    if (!criteres.nom.trimmed().isEmpty()) {
        query.bindValue(":nom", "%" + criteres.nom.trimmed() + "%");
    }
    if (!criteres.prenom.trimmed().isEmpty()) {
        query.bindValue(":prenom", "%" + criteres.prenom.trimmed() + "%");
    }
    if (!criteres.statut.trimmed().isEmpty()) {
        query.bindValue(":statut", criteres.statut.trimmed());
    }
    if (criteres.ageMin > 0) {
        query.bindValue(":age_min", criteres.ageMin);
    }
    if (criteres.ageMax > 0) {
        query.bindValue(":age_max", criteres.ageMax);
    }

    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return resultat;
    }

    while (query.next()) {
        resultat.append(mapStagiaire(query));
    }

    return resultat;
}

QList<Stagiaire> StagiaireService::trier(const StagiaireTri& criteres, QString* error) const
{
    QList<Stagiaire> resultat;
    const QString sql =
        "SELECT ID_STAGIAIRE, NOM, PRENOM, EMAIL, TELEPHONE, DATE_NAISS, STATUT "
        "FROM STAGIAIRE ORDER BY " + buildOrderClause(criteres);

    QSqlQuery query(Connection::instance().database());
    if (!query.exec(sql)) {
        if (error) {
            *error = query.lastError().text();
        }
        return resultat;
    }

    while (query.next()) {
        resultat.append(mapStagiaire(query));
    }

    return resultat;
}
