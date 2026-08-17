#ifndef STAGIAIRE_H
#define STAGIAIRE_H

#include <QDate>
#include <QList>
#include <QString>

struct Stagiaire
{
    int id = 0;
    QString nom;
    QString prenom;
    QString email;
    QString telephone;
    QDate dateNaissance;
    QString statut = "ACTIF";
};

struct StagiaireRecherche
{
    QString nom;
    QString prenom;
    QString statut;
    int ageMin = 0;
    int ageMax = 0;
};

struct StagiaireTri
{
    bool parNom = true;
    bool parPrenom = false;
    bool parDateNaissance = false;
    bool croissant = true;
};

class StagiaireService
{
public:
    bool ajouter(const Stagiaire& stagiaire, QString* error = nullptr);
    bool modifier(const Stagiaire& stagiaire, QString* error = nullptr);
    bool supprimer(int id, QString* error = nullptr);
    QList<Stagiaire> afficher(QString* error = nullptr) const;
    QList<Stagiaire> rechercher(const StagiaireRecherche& criteres, QString* error = nullptr) const;
    QList<Stagiaire> trier(const StagiaireTri& criteres, QString* error = nullptr) const;

    static bool valider(const Stagiaire& stagiaire, QString* error = nullptr);
};

#endif // STAGIAIRE_H
