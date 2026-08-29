#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>

namespace Ui {
class Login;
}

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login() override;

    QString getUsernameConnecte() const;

private slots:
    void on_btnConnexion_clicked();
    void on_btnQuitter_clicked();
    void on_chkShowPassword_toggled(bool checked);

private:
    Ui::Login *ui;
    QString usernameConnecte;

    bool authentifier(const QString &user, const QString &pass);
};

#endif // LOGIN_H
