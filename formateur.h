#ifndef FORMATEUR_H
#define FORMATEUR_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>

class Formateur
{
private:
    int id;
    QString cin;
    QString nom;
    QString prenom;
    QString email;
    QString telephone;
    QString specialite;
    QString statut;

public:
    Formateur();
    Formateur(int id, QString cin, QString nom, QString prenom, QString email, QString telephone, QString specialite, QString statut);
    Formateur(QString cin, QString nom, QString prenom, QString email, QString telephone, QString specialite, QString statut);

    // Getters
    int getId() const { return id; }
    QString getCin() const { return cin; }
    QString getNom() const { return nom; }
    QString getPrenom() const { return prenom; }
    QString getEmail() const { return email; }
    QString getTelephone() const { return telephone; }
    QString getSpecialite() const { return specialite; }
    QString getStatut() const { return statut; }

    // Setters
    void setId(int i) { id = i; }
    void setCin(const QString &c) { cin = c; }
    void setNom(const QString &n) { nom = n; }
    void setPrenom(const QString &p) { prenom = p; }
    void setEmail(const QString &e) { email = e; }
    void setTelephone(const QString &t) { telephone = t; }
    void setSpecialite(const QString &s) { specialite = s; }
    void setStatut(const QString &st) { statut = st; }

    // Requêtes C++ Pures (CRUD)
    bool ajouter();
    bool modifier(int id);
    bool supprimer(int id);
    QSqlQueryModel* afficher();
    QSqlQueryModel* rechercher(const QString &valeur, const QString &critere = "Tous");
    QSqlQueryModel* trier(const QString &critere, const QString &ordre);

    // Métiers Avancés
    static QMap<QString, int> obtenirStatistiquesParSpecialite();
    static bool exporterPDF(const QString &filePath);
    static bool exporterCSV(const QString &filePath);
    static bool genererBadgePDF(const QString &filePath, const Formateur &f);
};

#endif // FORMATEUR_H
