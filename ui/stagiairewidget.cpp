#include "stagiairewidget.h"
#include "./ui_stagiairewidget.h"

#include <QAbstractItemView>
#include <QDate>
#include <QMessageBox>
#include <QTableWidgetItem>

StagiaireWidget::StagiaireWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StagiaireWidget)
{
    ui->setupUi(this);

    ui->tableStagiaires->setColumnCount(7);
    ui->tableStagiaires->setHorizontalHeaderLabels(
        {"ID", "Nom", "Prénom", "Email", "Téléphone", "Date naissance", "Statut"});
    ui->tableStagiaires->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableStagiaires->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableStagiaires->horizontalHeader()->setStretchLastSection(true);

    ui->comboStatut->addItems({"ACTIF", "INACTIF", "DIPLOME"});
    ui->comboRechercheStatut->addItem("Tous", "");
    ui->comboRechercheStatut->addItems({"ACTIF", "INACTIF", "DIPLOME"});

    connect(ui->btnAjouter, &QPushButton::clicked, this, &StagiaireWidget::onAjouter);
    connect(ui->btnModifier, &QPushButton::clicked, this, &StagiaireWidget::onModifier);
    connect(ui->btnSupprimer, &QPushButton::clicked, this, &StagiaireWidget::onSupprimer);
    connect(ui->btnAfficher, &QPushButton::clicked, this, &StagiaireWidget::onAfficher);
    connect(ui->btnRechercher, &QPushButton::clicked, this, &StagiaireWidget::onRechercher);
    connect(ui->btnTrier, &QPushButton::clicked, this, &StagiaireWidget::onTrier);
    connect(ui->tableStagiaires, &QTableWidget::itemSelectionChanged,
            this, &StagiaireWidget::onSelectionChanged);

    onAfficher();
}

StagiaireWidget::~StagiaireWidget()
{
    delete ui;
}

void StagiaireWidget::remplirTableau(const QList<Stagiaire>& stagiaires)
{
    ui->tableStagiaires->setRowCount(stagiaires.size());

    for (int row = 0; row < stagiaires.size(); ++row) {
        const Stagiaire& s = stagiaires.at(row);
        ui->tableStagiaires->setItem(row, 0, new QTableWidgetItem(QString::number(s.id)));
        ui->tableStagiaires->setItem(row, 1, new QTableWidgetItem(s.nom));
        ui->tableStagiaires->setItem(row, 2, new QTableWidgetItem(s.prenom));
        ui->tableStagiaires->setItem(row, 3, new QTableWidgetItem(s.email));
        ui->tableStagiaires->setItem(row, 4, new QTableWidgetItem(s.telephone));
        ui->tableStagiaires->setItem(row, 5, new QTableWidgetItem(s.dateNaissance.toString("dd/MM/yyyy")));
        ui->tableStagiaires->setItem(row, 6, new QTableWidgetItem(s.statut));
    }
}

Stagiaire StagiaireWidget::lireFormulaire() const
{
    Stagiaire stagiaire;
    stagiaire.id = m_selectionId;
    stagiaire.nom = ui->editNom->text();
    stagiaire.prenom = ui->editPrenom->text();
    stagiaire.email = ui->editEmail->text();
    stagiaire.telephone = ui->editTelephone->text();
    stagiaire.dateNaissance = ui->editDateNaissance->date();
    stagiaire.statut = ui->comboStatut->currentText();
    return stagiaire;
}

void StagiaireWidget::remplirFormulaire(const Stagiaire& stagiaire)
{
    m_selectionId = stagiaire.id;
    ui->editNom->setText(stagiaire.nom);
    ui->editPrenom->setText(stagiaire.prenom);
    ui->editEmail->setText(stagiaire.email);
    ui->editTelephone->setText(stagiaire.telephone);
    ui->editDateNaissance->setDate(stagiaire.dateNaissance);
    ui->comboStatut->setCurrentText(stagiaire.statut);
}

void StagiaireWidget::viderFormulaire()
{
    m_selectionId = 0;
    ui->editNom->clear();
    ui->editPrenom->clear();
    ui->editEmail->clear();
    ui->editTelephone->clear();
    ui->editDateNaissance->setDate(QDate::currentDate());
    ui->comboStatut->setCurrentIndex(0);
    ui->tableStagiaires->clearSelection();
}

void StagiaireWidget::onAjouter()
{
    QString error;
    if (!m_service.ajouter(lireFormulaire(), &error)) {
        QMessageBox::warning(this, "Ajout stagiaire", error);
        return;
    }

    viderFormulaire();
    onAfficher();
}

void StagiaireWidget::onModifier()
{
    if (m_selectionId <= 0) {
        QMessageBox::information(this, "Modification", "Sélectionnez un stagiaire dans le tableau.");
        return;
    }

    QString error;
    if (!m_service.modifier(lireFormulaire(), &error)) {
        QMessageBox::warning(this, "Modification stagiaire", error);
        return;
    }

    viderFormulaire();
    onAfficher();
}

void StagiaireWidget::onSupprimer()
{
    if (m_selectionId <= 0) {
        QMessageBox::information(this, "Suppression", "Sélectionnez un stagiaire dans le tableau.");
        return;
    }

    const auto reponse = QMessageBox::question(
        this,
        "Confirmation",
        "Voulez-vous supprimer ce stagiaire ?");

    if (reponse != QMessageBox::Yes) {
        return;
    }

    QString error;
    if (!m_service.supprimer(m_selectionId, &error)) {
        QMessageBox::warning(this, "Suppression stagiaire", error);
        return;
    }

    viderFormulaire();
    onAfficher();
}

void StagiaireWidget::onAfficher()
{
    QString error;
    const QList<Stagiaire> stagiaires = m_service.afficher(&error);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Affichage stagiaires", error);
        return;
    }

    remplirTableau(stagiaires);
}

void StagiaireWidget::onRechercher()
{
    StagiaireRecherche criteres;
    criteres.nom = ui->editRechercheNom->text();
    criteres.prenom = ui->editRecherchePrenom->text();
    criteres.statut = ui->comboRechercheStatut->currentData().toString();
    criteres.ageMin = ui->spinAgeMin->value();
    criteres.ageMax = ui->spinAgeMax->value();

    QString error;
    const QList<Stagiaire> stagiaires = m_service.rechercher(criteres, &error);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Recherche stagiaires", error);
        return;
    }

    remplirTableau(stagiaires);
}

void StagiaireWidget::onTrier()
{
    StagiaireTri criteres;
    criteres.parNom = ui->checkTriNom->isChecked();
    criteres.parPrenom = ui->checkTriPrenom->isChecked();
    criteres.parDateNaissance = ui->checkTriDate->isChecked();
    criteres.croissant = ui->radioTriAsc->isChecked();

    QString error;
    const QList<Stagiaire> stagiaires = m_service.trier(criteres, &error);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Tri stagiaires", error);
        return;
    }

    remplirTableau(stagiaires);
}

void StagiaireWidget::onSelectionChanged()
{
    const int row = ui->tableStagiaires->currentRow();
    if (row < 0) {
        return;
    }

    Stagiaire stagiaire;
    stagiaire.id = ui->tableStagiaires->item(row, 0)->text().toInt();
    stagiaire.nom = ui->tableStagiaires->item(row, 1)->text();
    stagiaire.prenom = ui->tableStagiaires->item(row, 2)->text();
    stagiaire.email = ui->tableStagiaires->item(row, 3)->text();
    stagiaire.telephone = ui->tableStagiaires->item(row, 4)->text();
    stagiaire.dateNaissance = QDate::fromString(ui->tableStagiaires->item(row, 5)->text(), "dd/MM/yyyy");
    stagiaire.statut = ui->tableStagiaires->item(row, 6)->text();
    remplirFormulaire(stagiaire);
}
