#ifndef FORMATION_H
#define FORMATION_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Formation
{
private:
    int id;
    QString intitule;
    QString domaine;
    int duree;
    double prix;
    QString statut;

public:
    Formation();
    Formation(int id, QString intitule, QString domaine, int duree, double prix, QString statut);
    Formation(QString intitule, QString domaine, int duree, double prix, QString statut);

    // Getters
    int getId() const { return id; }
    QString getIntitule() const { return intitule; }
    QString getDomaine() const { return domaine; }
    int getDuree() const { return duree; }
    double getPrix() const { return prix; }
    QString getStatut() const { return statut; }

    // Setters
    void setId(int i) { id = i; }
    void setIntitule(const QString &i) { intitule = i; }
    void setDomaine(const QString &d) { domaine = d; }
    void setDuree(int d) { duree = d; }
    void setPrix(double p) { prix = p; }
    void setStatut(const QString &s) { statut = s; }

    // CRUD
    bool ajouter();
    bool modifier(int id);
    bool supprimer(int id);
    QSqlQueryModel* afficher();
    QSqlQueryModel* rechercher(const QString &valeur);
    QSqlQueryModel* trier(const QString &critere, const QString &ordre);
    static bool exporterPDF(const QString &filePath);
};

#endif // FORMATION_H
