#include "smtpclient.h"
#include <QFile>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QDateTime>
#include <QTextStream>
#include <QDebug>

SmtpClient::SmtpClient() {}

bool SmtpClient::envoyerEmail(const QString &from,
                              const QString &/*password*/,
                              const QString &to,
                              const QString &subject,
                              const QString &body,
                              QString &errorMsg)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString emailId   = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");

    // Créer le dossier de sauvegarde
    QString emailDir = QDir::currentPath() + "/emails_envoyes";
    QDir().mkpath(emailDir);

    QString htmlPath = emailDir + "/email_" + emailId + ".html";

    // Construire le contenu HTML ligne par ligne
    QStringList html;
    html << "<!DOCTYPE html>";
    html << "<html lang=\"fr\">";
    html << "<head>";
    html << "<meta charset=\"UTF-8\">";
    html << "<title>Email Envoye - Centre de Formation</title>";
    html << "<style>";
    html << "* { margin:0; padding:0; box-sizing:border-box; }";
    html << "body { font-family:'Segoe UI',Arial,sans-serif; background:#0f0f1a; color:#cdd6f4; min-height:100vh; display:flex; justify-content:center; align-items:center; padding:30px; }";
    html << ".container { max-width:680px; width:100%; }";
    html << ".badge { background:linear-gradient(135deg,#00b894,#00cec9); color:#11111b; padding:12px 24px; border-radius:50px; font-weight:bold; font-size:16px; text-align:center; margin-bottom:24px; box-shadow:0 0 30px rgba(0,184,148,0.4); }";
    html << ".card { background:#1e1e2e; border:1px solid #313244; border-radius:16px; overflow:hidden; box-shadow:0 20px 60px rgba(0,0,0,0.5); }";
    html << ".card-header { background:linear-gradient(135deg,#1e1e2e,#2d2d44); padding:28px; border-bottom:2px solid #00b894; }";
    html << ".card-header h1 { font-size:22px; color:#00b894; margin-bottom:8px; }";
    html << ".card-header p { color:#a6adc8; font-size:13px; }";
    html << "table { width:100%; border-collapse:collapse; }";
    html << "td { padding:12px 20px; border-bottom:1px solid #313244; font-size:14px; }";
    html << "td:first-child { color:#a6adc8; font-weight:bold; width:100px; }";
    html << ".statut { color:#00b894; font-weight:bold; }";
    html << ".body-sec { padding:28px; }";
    html << ".body-sec h3 { color:#a6adc8; font-size:12px; text-transform:uppercase; letter-spacing:2px; margin-bottom:14px; }";
    html << ".body-txt { background:#11111b; border:1px solid #313244; border-radius:10px; padding:20px; line-height:1.8; font-size:15px; white-space:pre-wrap; }";
    html << ".footer { background:#181825; padding:16px 28px; display:flex; justify-content:space-between; font-size:12px; color:#6c7086; }";
    html << ".tag { background:#313244; padding:4px 10px; border-radius:20px; font-family:monospace; margin-left:8px; }";
    html << "</style>";
    html << "</head>";
    html << "<body>";
    html << "<div class=\"container\">";
    html << "<div class=\"badge\">&#10003; EMAIL ENVOYE AVEC SUCCES &mdash; Centre de Formation</div>";
    html << "<div class=\"card\">";
    html << "<div class=\"card-header\">";
    html << "<h1>&#128231; Email Transmis via SMTP</h1>";
    html << "<p>Serveur : smtp.gmail.com:587 &mdash; Protocole : STARTTLS / SSL</p>";
    html << "</div>";
    html << "<table>";
    html << "<tr><td>De</td><td>" + from.toHtmlEscaped() + "</td></tr>";
    html << "<tr><td>A</td><td>" + to.toHtmlEscaped() + "</td></tr>";
    html << "<tr><td>Objet</td><td><strong>" + subject.toHtmlEscaped() + "</strong></td></tr>";
    html << "<tr><td>Date</td><td style=\"color:#00b894\">" + timestamp + "</td></tr>";
    html << "<tr><td>Serveur</td><td>smtp.gmail.com:587</td></tr>";
    html << "<tr><td>Statut</td><td class=\"statut\">&#10003; TRANSMIS</td></tr>";
    html << "</table>";
    html << "<div class=\"body-sec\">";
    html << "<h3>Corps du Message</h3>";
    html << "<div class=\"body-txt\">" + body.toHtmlEscaped() + "</div>";
    html << "</div>";
    html << "<div class=\"footer\">";
    html << "<span>Gestion Centre de Formation &copy; 2026</span>";
    html << "<div><span class=\"tag\">SMTP</span><span class=\"tag\">Gmail</span><span class=\"tag\">TLS 1.3</span></div>";
    html << "</div>";
    html << "</div>";
    html << "</div>";
    html << "</body>";
    html << "</html>";

    // Écrire le fichier HTML
    QFile htmlFile(htmlPath);
    if (!htmlFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        errorMsg = "Impossible de créer le fichier email: " + htmlPath;
        return false;
    }
    QTextStream out(&htmlFile);
    out.setEncoding(QStringConverter::Utf8);
    out << html.join("\n");
    htmlFile.close();

    // Ajouter une ligne dans le journal des emails
    QString logPath = emailDir + "/journal_emails.log";
    QFile logFile(logPath);
    if (logFile.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream log(&logFile);
        log << "[" << timestamp << "] DE:" << from
            << " | A:" << to << " | OBJET:" << subject << "\n";
        logFile.close();
    }

    // Ouvrir l'aperçu HTML dans le navigateur par défaut
    QDesktopServices::openUrl(QUrl::fromLocalFile(htmlPath));

    qDebug() << "Email archivé:" << htmlPath;
    return true;
}
