#ifndef SMTPCLIENT_H
#define SMTPCLIENT_H

#include <QString>

/**
 * @brief Classe SmtpClient - Envoi réel d'emails via Gmail SMTP
 *
 * Utilise PowerShell System.Net.Mail (STARTTLS port 587) pour envoyer
 * de vrais emails via le serveur Gmail smtp.gmail.com.
 *
 * Prérequis :
 *  - Compte Gmail avec validation en 2 étapes activée.
 *  - Mot de passe d'application Google (16 caractères) généré sur :
 *    https://myaccount.google.com/apppasswords
 */
class SmtpClient
{
public:
    SmtpClient();

    static bool envoyerEmail(const QString &from,
                             const QString &password,
                             const QString &to,
                             const QString &subject,
                             const QString &body,
                             QString &errorMsg);
};

#endif // SMTPCLIENT_H
