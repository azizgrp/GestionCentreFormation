#ifndef STAGIAIRE_H
#define STAGIAIRE_H

#include <QString>
#include <QDate>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>

class Stagiaire
{
private:
    int id;
    QString nom;
    QString prenom;
    QString email;
    QString telephone;
    QDate dateNaissance;
    QString statut;

public:
    Stagiaire();
    Stagiaire(int id, QString nom, QString prenom, QString email, QString telephone, QDate dateNaissance, QString statut);
    Stagiaire(QString nom, QString prenom, QString email, QString telephone, QDate dateNaissance, QString statut);

    // Getters
    int getId() const { return id; }
    QString getNom() const { return nom; }
    QString getPrenom() const { return prenom; }
    QString getEmail() const { return email; }
    QString getTelephone() const { return telephone; }
    QDate getDateNaissance() const { return dateNaissance; }
    QString getStatut() const { return statut; }

    // Setters
    void setId(int i) { id = i; }
    void setNom(const QString &n) { nom = n; }
    void setPrenom(const QString &p) { prenom = p; }
    void setEmail(const QString &e) { email = e; }
    void setTelephone(const QString &t) { telephone = t; }
    void setDateNaissance(const QDate &d) { dateNaissance = d; }
    void setStatut(const QString &s) { statut = s; }

    // Opérations CRUD
    bool ajouter();
    bool modifier(int id);
    bool supprimer(int id);
    QSqlQueryModel* afficher();
    QSqlQueryModel* rechercher(const QString &valeur);
    QSqlQueryModel* trier(const QString &critere, const QString &ordre);

    // Métiers
    static QMap<QString, int> obtenirStatistiquesParStatut();
    static bool exporterPDF(const QString &filePath);
};

#endif // STAGIAIRE_H
