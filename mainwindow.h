#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModelIndex>
#include "connection.h"
#include "formateur.h"
#include "cours.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // Slots Formateur
    void on_btnAjouterFormateur_clicked();
    void on_btnViderFormateur_clicked();
    void on_btnModifierFormateur_clicked();
    void on_btnSupprimerFormateur_clicked();
    void on_btnAfficherFormateur_clicked();
    void on_tableFormateurs_clicked(const QModelIndex &index);
    void on_txtRechercheFormateur_textChanged(const QString &arg1);
    void on_btnTriFormateur_clicked();
    void on_btnStatsFormateur_clicked();
    void on_btnExportPDFFormateur_clicked();
    void on_btnExportCSVFormateur_clicked();
    void on_btnGenererBadge_clicked();
    void on_btnEnvoyerEmail_clicked();

    // Slots Cours
    void on_btnAjouterCours_clicked();
    void on_btnViderCours_clicked();
    void on_btnModifierCours_clicked();
    void on_btnSupprimerCours_clicked();
    void on_btnAfficherCours_clicked();
    void on_tableCours_clicked(const QModelIndex &index);
    void on_txtRechercheCours_textChanged(const QString &arg1);
    void on_btnTriCours_clicked();
    void on_btnStatsCours_clicked();
    void on_btnExportPDFCours_clicked();
    void on_btnExportCSVCours_clicked();
    void on_btnGenererCertificat_clicked();
    void on_btnEnvoyerEmailCours_clicked();

private:
    Ui::MainWindow *ui;
    Formateur tmpFormateur;
    Cours tmpCours;
    int selectedFormateurId;
    int selectedCoursId;

    void rafraichirTables();
    void rafraichirGraphiques();
    void viderChampsFormateur();
    void viderChampsCours();
    bool validerFormateur();
    bool validerCours();
};

#endif // MAINWINDOW_H
