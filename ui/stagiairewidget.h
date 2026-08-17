#ifndef STAGIAIREWIDGET_H
#define STAGIAIREWIDGET_H

#include <QWidget>

#include "../entities/stagiaire.h"

namespace Ui {
class StagiaireWidget;
}

class StagiaireWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StagiaireWidget(QWidget *parent = nullptr);
    ~StagiaireWidget() override;

private slots:
    void onAjouter();
    void onModifier();
    void onSupprimer();
    void onAfficher();
    void onRechercher();
    void onTrier();
    void onSelectionChanged();

private:
    void remplirTableau(const QList<Stagiaire>& stagiaires);
    Stagiaire lireFormulaire() const;
    void remplirFormulaire(const Stagiaire& stagiaire);
    void viderFormulaire();

    Ui::StagiaireWidget *ui;
    StagiaireService m_service;
    int m_selectionId = 0;
};

#endif // STAGIAIREWIDGET_H
