#ifndef CONNECTION_H
#define CONNECTION_H

#include <QSqlDatabase>
#include <QString>

class Connection
{
public:
    static Connection& instance();

    bool open();
    void close();
    bool isOpen() const;
    QSqlDatabase database() const;
    QString lastError() const;

    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;

private:
    Connection();
    ~Connection();

    QSqlDatabase m_db;
    QString m_lastError;
};

#endif // CONNECTION_H
