#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "smtpclient.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QRegularExpression>
#include <QDateTime>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Initialisation de la connexion Oracle / SQLite
    Connection c;
    if (!c.createconnect()) {
        QMessageBox::critical(this, "Erreur Connexion Base de Données", 
                              "Impossible d'établir la connexion avec la base de données Oracle / SQLite.");
    }

    selectedFormateurId = -1;
    selectedCoursId = -1;

    rafraichirTables();
    statusBar()->showMessage("⚡ Application Gestion Centre de Formation initialisée avec succès", 5000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::rafraichirTables()
{
    // Charger la liste des formateurs
    QSqlQueryModel *modelFormateurs = tmpFormateur.afficher();
    ui->tableFormateurs->setModel(modelFormateurs);
    ui->tableFormateurs->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Charger la liste des cours
    QSqlQueryModel *modelCours = tmpCours.afficher();
    ui->tableCours->setModel(modelCours);
    ui->tableCours->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Calcul des KPI Cards du Dashboard Superior
    int countF = modelFormateurs->rowCount();
    ui->lblKpiFormateurs->setText(QString("%1 Formateurs").arg(countF));

    int countActifsF = 0;
    QSqlQuery queryActif("SELECT COUNT(*) FROM formateurs WHERE statut = 'ACTIF'");
    if (queryActif.next()) countActifsF = queryActif.value(0).toInt();
    ui->lblKpiFormateursActifs->setText(QString("%1 Actifs").arg(countActifsF));

    int countC = modelCours->rowCount();
    ui->lblKpiCours->setText(QString("%1 Cours").arg(countC));

    double totalPrix = 0.0;
    QSqlQuery queryPrix("SELECT SUM(prix) FROM cours");
    if (queryPrix.next()) totalPrix = queryPrix.value(0).toDouble();
    ui->lblKpiValeur->setText(QString("%1 TND").arg(QString::number(totalPrix, 'f', 2)));

    // Mise à jour automatique des graphiques
    rafraichirGraphiques();
}

void MainWindow::rafraichirGraphiques()
{
    // Render Graphique Visuel pour Formateurs
    QMap<QString, int> statsF = Formateur::obtenirStatistiquesParSpecialite();
    int totalF = 0;
    for (int count : statsF.values()) totalF += count;

    QString colors[] = {"#00b894", "#0984e3", "#6c5ce7", "#fdcb6e", "#e17055", "#e84393"};
    int colorIdx = 0;

    QString htmlF = "<html><head><style>"
                    "body { font-family: 'Segoe UI', sans-serif; background-color: #11111b; color: #cdd6f4; padding: 15px; }"
                    ".chart-title { font-size: 16px; font-weight: bold; color: #00b894; margin-bottom: 15px; border-bottom: 1px solid #313244; padding-bottom: 5px; }"
                    ".bar-container { margin-bottom: 12px; }"
                    ".bar-label { font-size: 13px; font-weight: bold; color: #cdd6f4; margin-bottom: 4px; display: flex; justify-content: space-between; }"
                    ".bar-track { background-color: #181825; border-radius: 6px; height: 22px; overflow: hidden; border: 1px solid #313244; }"
                    ".bar-fill { height: 100%; text-align: right; padding-right: 8px; font-size: 11px; font-weight: bold; color: #11111b; line-height: 22px; border-radius: 6px; }"
                    "</style></head><body>";
    htmlF += "<div class='chart-title'>📊 Graphique de Répartition des Formateurs par Spécialité (Total: " + QString::number(totalF) + ")</div>";

    if (totalF == 0) {
        htmlF += "<p style='color: #a6adc8;'>Aucun formateur disponible pour le moment.</p>";
    } else {
        for (auto it = statsF.begin(); it != statsF.end(); ++it) {
            double pct = (double(it.value()) / totalF) * 100.0;
            QString c = colors[colorIdx % 6];
            colorIdx++;
            htmlF += QString(
                "<div class='bar-container'>"
                "<div class='bar-label'><span>Spécialité : <b>%1</b></span> <span>%2 Formateur(s) (%3%)</span></div>"
                "<div class='bar-track'><div class='bar-fill' style='width: %4%; background-color: %5;'>%3%</div></div>"
                "</div>"
            ).arg(it.key(), QString::number(it.value()), QString::number(pct, 'f', 1), QString::number(qMax(pct, 5.0), 'f', 1), c);
        }
    }
    htmlF += "</body></html>";
    ui->txtStatsFormateur->setHtml(htmlF);

    // Render Graphique Visuel pour Cours
    QMap<QString, int> statsC = Cours::obtenirStatistiquesParDomaine();
    int totalC = 0;
    for (int count : statsC.values()) totalC += count;

    colorIdx = 0;
    QString htmlC = "<html><head><style>"
                    "body { font-family: 'Segoe UI', sans-serif; background-color: #11111b; color: #cdd6f4; padding: 15px; }"
                    ".chart-title { font-size: 16px; font-weight: bold; color: #00b894; margin-bottom: 15px; border-bottom: 1px solid #313244; padding-bottom: 5px; }"
                    ".bar-container { margin-bottom: 12px; }"
                    ".bar-label { font-size: 13px; font-weight: bold; color: #cdd6f4; margin-bottom: 4px; display: flex; justify-content: space-between; }"
                    ".bar-track { background-color: #181825; border-radius: 6px; height: 22px; overflow: hidden; border: 1px solid #313244; }"
                    ".bar-fill { height: 100%; text-align: right; padding-right: 8px; font-size: 11px; font-weight: bold; color: #11111b; line-height: 22px; border-radius: 6px; }"
                    "</style></head><body>";
    htmlC += "<div class='chart-title'>📊 Graphique de Répartition des Cours par Domaine (Total: " + QString::number(totalC) + ")</div>";

    if (totalC == 0) {
        htmlC += "<p style='color: #a6adc8;'>Aucun cours disponible pour le moment.</p>";
    } else {
        for (auto it = statsC.begin(); it != statsC.end(); ++it) {
            double pct = (double(it.value()) / totalC) * 100.0;
            QString c = colors[colorIdx % 6];
            colorIdx++;
            htmlC += QString(
                "<div class='bar-container'>"
                "<div class='bar-label'><span>Domaine : <b>%1</b></span> <span>%2 Cours (%3%)</span></div>"
                "<div class='bar-track'><div class='bar-fill' style='width: %4%; background-color: %5;'>%3%</div></div>"
                "</div>"
            ).arg(it.key(), QString::number(it.value()), QString::number(pct, 'f', 1), QString::number(qMax(pct, 5.0), 'f', 1), c);
        }
    }
    htmlC += "</body></html>";
    ui->txtStatsCours->setHtml(htmlC);
}

void MainWindow::viderChampsFormateur()
{
    ui->txtCinFormateur->clear();
    ui->txtNomFormateur->clear();
    ui->txtPrenomFormateur->clear();
    ui->txtEmailFormateur->clear();
    ui->txtTelFormateur->clear();
    ui->txtSpecialiteFormateur->clear();
    ui->comboStatutFormateur->setCurrentIndex(0);
    selectedFormateurId = -1;
}

void MainWindow::viderChampsCours()
{
    ui->txtCodeCours->clear();
    ui->txtIntituleCours->clear();
    ui->txtDomaineCours->clear();
    ui->spinDureeCours->setValue(30);
    ui->doubleSpinPrixCours->setValue(450.0);
    ui->comboStatutCours->setCurrentIndex(0);
    selectedCoursId = -1;
}

bool MainWindow::validerFormateur()
{
    QRegularExpression cinRegex("^[0-9]{8}$");
    if (!cinRegex.match(ui->txtCinFormateur->text().trimmed()).hasMatch()) {
        QMessageBox::warning(this, "Validation", "Le numéro CIN doit comporter exactement 8 chiffres.");
        return false;
    }
    if (ui->txtNomFormateur->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le champ Nom est obligatoire.");
        return false;
    }
    if (ui->txtPrenomFormateur->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Le champ Prénom est obligatoire.");
        return false;
    }
    QRegularExpression emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    if (!emailRegex.match(ui->txtEmailFormateur->text().trimmed()).hasMatch()) {
        QMessageBox::warning(this, "Validation", "Adresse email invalide.");
        return false;
    }
    QRegularExpression phoneRegex("^[0-9]{8,15}$");
    if (!phoneRegex.match(ui->txtTelFormateur->text().trimmed()).hasMatch()) {
        QMessageBox::warning(this, "Validation", "Numéro de téléphone invalide (8 à 15 chiffres).");
        return false;
    }
    if (ui->txtSpecialiteFormateur->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Spécialité obligatoire.");
        return false;
    }
    return true;
}

bool MainWindow::validerCours()
{
    if (ui->txtCodeCours->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Code du cours obligatoire.");
        return false;
    }
    if (ui->txtIntituleCours->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Intitulé du cours obligatoire.");
        return false;
    }
    if (ui->txtDomaineCours->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation", "Domaine du cours obligatoire.");
        return false;
    }
    return true;
}

void MainWindow::on_btnViderFormateur_clicked()
{
    viderChampsFormateur();
    statusBar()->showMessage("🧹 Formulaire du formateur réinitialisé", 3000);
}

void MainWindow::on_btnViderCours_clicked()
{
    viderChampsCours();
    statusBar()->showMessage("🧹 Formulaire du cours réinitialisé", 3000);
}

// --- SLOTS FORMATEURS ---

void MainWindow::on_btnAjouterFormateur_clicked()
{
    if (!validerFormateur()) return;

    Formateur f(
        ui->txtCinFormateur->text().trimmed(),
        ui->txtNomFormateur->text().trimmed(),
        ui->txtPrenomFormateur->text().trimmed(),
        ui->txtEmailFormateur->text().trimmed(),
        ui->txtTelFormateur->text().trimmed(),
        ui->txtSpecialiteFormateur->text().trimmed(),
        ui->comboStatutFormateur->currentText()
    );

    if (f.ajouter()) {
        statusBar()->showMessage("✅ Formateur '" + f.getNom() + "' ajouté avec succès à " + QTime::currentTime().toString("hh:mm:ss"), 6000);
        QMessageBox::information(this, "Succès", "Le formateur a été ajouté avec succès !");
        rafraichirTables();
        viderChampsFormateur();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de l'ajout du formateur.");
    }
}

void MainWindow::on_btnModifierFormateur_clicked()
{
    if (selectedFormateurId == -1) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un formateur dans la table.");
        return;
    }

    if (!validerFormateur()) return;

    Formateur f(
        ui->txtCinFormateur->text().trimmed(),
        ui->txtNomFormateur->text().trimmed(),
        ui->txtPrenomFormateur->text().trimmed(),
        ui->txtEmailFormateur->text().trimmed(),
        ui->txtTelFormateur->text().trimmed(),
        ui->txtSpecialiteFormateur->text().trimmed(),
        ui->comboStatutFormateur->currentText()
    );

    if (f.modifier(selectedFormateurId)) {
        statusBar()->showMessage("✏️ Formateur modifié avec succès à " + QTime::currentTime().toString("hh:mm:ss"), 6000);
        QMessageBox::information(this, "Succès", "Informations mises à jour avec succès !");
        rafraichirTables();
        viderChampsFormateur();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la modification.");
    }
}

void MainWindow::on_btnSupprimerFormateur_clicked()
{
    if (selectedFormateurId == -1) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un formateur à supprimer.");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation", "Êtes-vous sûr de vouloir supprimer ce formateur ?",
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        if (tmpFormateur.supprimer(selectedFormateurId)) {
            statusBar()->showMessage("🗑️ Formateur supprimé à " + QTime::currentTime().toString("hh:mm:ss"), 6000);
            QMessageBox::information(this, "Succès", "Formateur supprimé.");
            rafraichirTables();
            viderChampsFormateur();
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la suppression.");
        }
    }
}

void MainWindow::on_btnAfficherFormateur_clicked()
{
    rafraichirTables();
    viderChampsFormateur();
    statusBar()->showMessage("🔄 Tables des formateurs réinitialisées", 4000);
}

void MainWindow::on_tableFormateurs_clicked(const QModelIndex &index)
{
    int row = index.row();
    QAbstractItemModel *model = ui->tableFormateurs->model();

    selectedFormateurId = model->data(model->index(row, 0)).toInt();
    ui->txtCinFormateur->setText(model->data(model->index(row, 1)).toString());
    ui->txtNomFormateur->setText(model->data(model->index(row, 2)).toString());
    ui->txtPrenomFormateur->setText(model->data(model->index(row, 3)).toString());
    ui->txtEmailFormateur->setText(model->data(model->index(row, 4)).toString());
    ui->txtTelFormateur->setText(model->data(model->index(row, 5)).toString());
    ui->txtSpecialiteFormateur->setText(model->data(model->index(row, 6)).toString());

    QString statut = model->data(model->index(row, 7)).toString();
    int idx = ui->comboStatutFormateur->findText(statut);
    if (idx != -1) ui->comboStatutFormateur->setCurrentIndex(idx);

    ui->txtEmailDestinataire->setText(ui->txtEmailFormateur->text());
    ui->txtEmailSujet->setText("Notification Officielle - Centre de Formation");
    ui->txtEmailMessage->setText(QString("Bonjour %1 %2,\n\nVoici votre notification officielle du centre de formation.").arg(ui->txtPrenomFormateur->text(), ui->txtNomFormateur->text()));
}

void MainWindow::on_txtRechercheFormateur_textChanged(const QString &arg1)
{
    QString critere = ui->comboSearchCritereFormateur->currentText();
    QSqlQueryModel *model = tmpFormateur.rechercher(arg1, critere);
    ui->tableFormateurs->setModel(model);
}

void MainWindow::on_btnTriFormateur_clicked()
{
    QString critere = ui->comboSortFormateur->currentText();
    QString ordre = (ui->comboOrderFormateur->currentText() == "Ascendant") ? "ASC" : "DESC";

    QSqlQueryModel *model = tmpFormateur.trier(critere, ordre);
    ui->tableFormateurs->setModel(model);
}

void MainWindow::on_btnStatsFormateur_clicked()
{
    rafraichirGraphiques();
    statusBar()->showMessage("📊 Graphique des formateurs mis à jour", 4000);
}

void MainWindow::on_btnExportPDFFormateur_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter Liste des Formateurs en PDF", "", "Fichiers PDF (*.pdf)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".pdf")) fileName += ".pdf";
        if (Formateur::exporterPDF(fileName)) {
            statusBar()->showMessage("📄 PDF des formateurs exporté", 5000);
            QMessageBox::information(this, "Succès", "Fichier PDF généré avec succès :\n" + fileName);
        } else {
            QMessageBox::critical(this, "Erreur", "Impossible de générer le fichier PDF.");
        }
    }
}

void MainWindow::on_btnExportCSVFormateur_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter Liste des Formateurs en CSV (Excel)", "", "Fichiers CSV (*.csv)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".csv")) fileName += ".csv";
        if (Formateur::exporterCSV(fileName)) {
            statusBar()->showMessage("📊 Fichier CSV des formateurs généré pour Excel", 5000);
            QMessageBox::information(this, "Succès", "Exportation CSV réussie :\n" + fileName);
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de l'exportation CSV.");
        }
    }
}

void MainWindow::on_btnGenererBadge_clicked()
{
    if (selectedFormateurId == -1) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un formateur dans la table avant de générer le badge.");
        return;
    }

    Formateur f(
        selectedFormateurId,
        ui->txtCinFormateur->text(),
        ui->txtNomFormateur->text(),
        ui->txtPrenomFormateur->text(),
        ui->txtEmailFormateur->text(),
        ui->txtTelFormateur->text(),
        ui->txtSpecialiteFormateur->text(),
        ui->comboStatutFormateur->currentText()
    );

    QString fileName = QFileDialog::getSaveFileName(this, "Générer Badge HD PDF", 
                                                    QString("Badge_%1_%2.pdf").arg(f.getNom(), f.getPrenom()), 
                                                    "Fichiers PDF (*.pdf)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".pdf")) fileName += ".pdf";
        if (Formateur::genererBadgePDF(fileName, f)) {
            statusBar()->showMessage("🪪 Badge HD généré avec succès", 5000);
            QMessageBox::information(this, "Succès", "Badge Professionnel HD généré avec succès :\n" + fileName);
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la génération du badge.");
        }
    }
}

void MainWindow::on_btnEnvoyerEmail_clicked()
{
    QString email = ui->txtEmailDestinataire->text().trimmed();
    QString sujet = ui->txtEmailSujet->text().trimmed();
    QString msg   = ui->txtEmailMessage->toPlainText().trimmed();

    if (email.isEmpty() || sujet.isEmpty() || msg.isEmpty()) {
        QMessageBox::warning(this, "Validation", "Veuillez remplir l'email destinataire, l'objet et le message.");
        return;
    }

    // --- Configuration de l'expéditeur Gmail ---
    // IMPORTANT : Remplacez ces valeurs par votre propre compte Gmail
    // et votre mot de passe d'application Google (16 caractères sans espaces).
    // Générer sur : Google Account > Sécurité > Mots de passe des applications
    const QString FROM     = "azizbenmemi992@gmail.com";
    const QString PASSWORD = "ysmhgcwdpdkrtjrk";

    statusBar()->showMessage("📧 Envoi de l'email en cours...", 0);

    QString errorMsg;
    bool success = SmtpClient::envoyerEmail(FROM, PASSWORD, email, sujet, msg, errorMsg);

    if (success) {
        statusBar()->showMessage("✅ Email envoyé réellement avec succès à " + email + " à "
                                 + QTime::currentTime().toString("hh:mm:ss"), 8000);
        QMessageBox::information(this, "✅ Email Envoyé",
                                 QString("L'email a été envoyé avec succès !\n\n"
                                         "De      : Centre de Formation\n"
                                         "À       : %1\n"
                                         "Objet   : %2").arg(email, sujet));
    } else {
        statusBar()->showMessage("❌ Échec de l'envoi de l'email", 6000);
        QMessageBox::critical(this, "❌ Erreur d'Envoi SMTP",
                              "L'envoi de l'email a échoué.\n\n" + errorMsg);
    }
}

// --- SLOTS COURS ---

void MainWindow::on_btnAjouterCours_clicked()
{
    if (!validerCours()) return;

    Cours c(
        ui->txtCodeCours->text().trimmed(),
        ui->txtIntituleCours->text().trimmed(),
        ui->txtDomaineCours->text().trimmed(),
        ui->spinDureeCours->value(),
        ui->doubleSpinPrixCours->value(),
        ui->comboStatutCours->currentText()
    );

    if (c.ajouter()) {
        statusBar()->showMessage("✅ Cours '" + c.getIntitule() + "' ajouté avec succès à " + QTime::currentTime().toString("hh:mm:ss"), 6000);
        QMessageBox::information(this, "Succès", "Le cours a été ajouté avec succès !");
        rafraichirTables();
        viderChampsCours();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de l'ajout du cours.");
    }
}

void MainWindow::on_btnModifierCours_clicked()
{
    if (selectedCoursId == -1) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un cours à modifier.");
        return;
    }

    if (!validerCours()) return;

    Cours c(
        ui->txtCodeCours->text().trimmed(),
        ui->txtIntituleCours->text().trimmed(),
        ui->txtDomaineCours->text().trimmed(),
        ui->spinDureeCours->value(),
        ui->doubleSpinPrixCours->value(),
        ui->comboStatutCours->currentText()
    );

    if (c.modifier(selectedCoursId)) {
        statusBar()->showMessage("✏️ Cours modifié avec succès à " + QTime::currentTime().toString("hh:mm:ss"), 6000);
        QMessageBox::information(this, "Succès", "Cours modifié avec succès !");
        rafraichirTables();
        viderChampsCours();
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la modification.");
    }
}

void MainWindow::on_btnSupprimerCours_clicked()
{
    if (selectedCoursId == -1) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un cours à supprimer.");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation", "Êtes-vous sûr de vouloir supprimer ce cours ?",
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        if (tmpCours.supprimer(selectedCoursId)) {
            statusBar()->showMessage("🗑️ Cours supprimé à " + QTime::currentTime().toString("hh:mm:ss"), 6000);
            QMessageBox::information(this, "Succès", "Cours supprimé.");
            rafraichirTables();
            viderChampsCours();
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la suppression.");
        }
    }
}

void MainWindow::on_btnAfficherCours_clicked()
{
    rafraichirTables();
    viderChampsCours();
    statusBar()->showMessage("🔄 Tables des cours réinitialisées", 4000);
}

void MainWindow::on_tableCours_clicked(const QModelIndex &index)
{
    int row = index.row();
    QAbstractItemModel *model = ui->tableCours->model();

    selectedCoursId = model->data(model->index(row, 0)).toInt();
    ui->txtCodeCours->setText(model->data(model->index(row, 1)).toString());
    ui->txtIntituleCours->setText(model->data(model->index(row, 2)).toString());
    ui->txtDomaineCours->setText(model->data(model->index(row, 3)).toString());
    ui->spinDureeCours->setValue(model->data(model->index(row, 4)).toInt());
    ui->doubleSpinPrixCours->setValue(model->data(model->index(row, 5)).toDouble());

    QString statut = model->data(model->index(row, 6)).toString();
    int idx = ui->comboStatutCours->findText(statut);
    if (idx != -1) ui->comboStatutCours->setCurrentIndex(idx);

    ui->txtEmailSujetCours->setText("Confirmation d'Inscription : " + ui->txtIntituleCours->text());
    ui->txtEmailMessageCours->setText(QString("Bonjour,\n\nNous vous confirmons votre inscription au cours '%1' (Code: %2).")
                                     .arg(ui->txtIntituleCours->text(), ui->txtCodeCours->text()));
}

void MainWindow::on_txtRechercheCours_textChanged(const QString &arg1)
{
    QString critere = ui->comboSearchCritereCours->currentText();
    QSqlQueryModel *model = tmpCours.rechercher(arg1, critere);
    ui->tableCours->setModel(model);
}

void MainWindow::on_btnTriCours_clicked()
{
    QString critere = ui->comboSortCours->currentText();
    QString ordre = (ui->comboOrderCours->currentText() == "Ascendant") ? "ASC" : "DESC";

    QSqlQueryModel *model = tmpCours.trier(critere, ordre);
    ui->tableCours->setModel(model);
}

void MainWindow::on_btnStatsCours_clicked()
{
    rafraichirGraphiques();
    statusBar()->showMessage("📊 Graphique des cours mis à jour", 4000);
}

void MainWindow::on_btnExportPDFCours_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter Catalogue des Cours en PDF", "", "Fichiers PDF (*.pdf)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".pdf")) fileName += ".pdf";
        if (Cours::exporterPDF(fileName)) {
            statusBar()->showMessage("📄 PDF des cours exporté", 5000);
            QMessageBox::information(this, "Succès", "Catalogue PDF généré :\n" + fileName);
        } else {
            QMessageBox::critical(this, "Erreur", "Impossible de générer le fichier PDF.");
        }
    }
}

void MainWindow::on_btnExportCSVCours_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter Catalogue des Cours en CSV (Excel)", "", "Fichiers CSV (*.csv)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".csv")) fileName += ".csv";
        if (Cours::exporterCSV(fileName)) {
            statusBar()->showMessage("📊 Fichier CSV des cours généré pour Excel", 5000);
            QMessageBox::information(this, "Succès", "Exportation CSV réussie :\n" + fileName);
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de l'exportation CSV.");
        }
    }
}

void MainWindow::on_btnGenererCertificat_clicked()
{
    if (selectedCoursId == -1) {
        QMessageBox::warning(this, "Sélection", "Veuillez sélectionner un cours dans la table avant de générer le certificat.");
        return;
    }

    Cours c(
        selectedCoursId,
        ui->txtCodeCours->text(),
        ui->txtIntituleCours->text(),
        ui->txtDomaineCours->text(),
        ui->spinDureeCours->value(),
        ui->doubleSpinPrixCours->value(),
        ui->comboStatutCours->currentText()
    );

    QString etudiant = ui->txtNomEtudiantCertificat->text().trimmed();

    QString fileName = QFileDialog::getSaveFileName(this, "Générer Certificat PDF HD", 
                                                    QString("Certificat_%1.pdf").arg(c.getCode()), 
                                                    "Fichiers PDF (*.pdf)");
    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".pdf")) fileName += ".pdf";
        if (Cours::genererCertificatPDF(fileName, c, etudiant)) {
            statusBar()->showMessage("📜 Certificat Orné HD généré avec succès", 5000);
            QMessageBox::information(this, "Succès", "Certificat / Attestation HD généré avec succès :\n" + fileName);
        } else {
            QMessageBox::critical(this, "Erreur", "Échec de la génération du certificat.");
        }
    }
}

void MainWindow::on_btnEnvoyerEmailCours_clicked()
{
    QString email = ui->txtEmailDestinataireCours->text().trimmed();
    QString sujet = ui->txtEmailSujetCours->text().trimmed();
    QString msg   = ui->txtEmailMessageCours->toPlainText().trimmed();

    if (email.isEmpty() || sujet.isEmpty() || msg.isEmpty()) {
        QMessageBox::warning(this, "Validation", "Veuillez remplir l'email destinataire, l'objet et le message.");
        return;
    }

    // --- Configuration de l'expéditeur Gmail ---
    const QString FROM     = "azizbenmemi992@gmail.com";
    const QString PASSWORD = "ysmhgcwdpdkrtjrk";

    statusBar()->showMessage("📧 Envoi de l'email en cours...", 0);

    QString errorMsg;
    bool success = SmtpClient::envoyerEmail(FROM, PASSWORD, email, sujet, msg, errorMsg);

    if (success) {
        statusBar()->showMessage("✅ Email envoyé réellement avec succès à " + email + " à "
                                 + QTime::currentTime().toString("hh:mm:ss"), 8000);
        QMessageBox::information(this, "✅ Email Envoyé",
                                 QString("L'email a été envoyé avec succès !\n\n"
                                         "De      : Centre de Formation\n"
                                         "À       : %1\n"
                                         "Objet   : %2").arg(email, sujet));
    } else {
        statusBar()->showMessage("❌ Échec de l'envoi de l'email", 6000);
        QMessageBox::critical(this, "❌ Erreur d'Envoi SMTP",
                              "L'envoi de l'email a échoué.\n\n" + errorMsg);
    }
}
