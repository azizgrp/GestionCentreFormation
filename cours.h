#ifndef COURS_H
#define COURS_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMap>

class Cours
{
private:
    int id;
    QString code;
    QString intitule;
    QString domaine;
    int duree;
    double prix;
    QString statut;

public:
    Cours();
    Cours(int id, QString code, QString intitule, QString domaine, int duree, double prix, QString statut);
    Cours(QString code, QString intitule, QString domaine, int duree, double prix, QString statut);

    // Getters
    int getId() const { return id; }
    QString getCode() const { return code; }
    QString getIntitule() const { return intitule; }
    QString getDomaine() const { return domaine; }
    int getDuree() const { return duree; }
    double getPrix() const { return prix; }
    QString getStatut() const { return statut; }

    // Setters
    void setId(int i) { id = i; }
    void setCode(const QString &c) { code = c; }
    void setIntitule(const QString &i) { intitule = i; }
    void setDomaine(const QString &d) { domaine = d; }
    void setDuree(int d) { duree = d; }
    void setPrix(double p) { prix = p; }
    void setStatut(const QString &s) { statut = s; }

    // Requêtes C++ Pures (CRUD)
    bool ajouter();
    bool modifier(int id);
    bool supprimer(int id);
    QSqlQueryModel* afficher();
    QSqlQueryModel* rechercher(const QString &valeur, const QString &critere = "Tous");
    QSqlQueryModel* trier(const QString &critere, const QString &ordre);

    // Métiers Avancés
    static QMap<QString, int> obtenirStatistiquesParDomaine();
    static bool exporterPDF(const QString &filePath);
    static bool exporterCSV(const QString &filePath);
    static bool genererCertificatPDF(const QString &filePath, const Cours &c, const QString &nomEtudiant);
};

#endif // COURS_H
