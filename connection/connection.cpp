#include "connection.h"

#include <QSqlError>

Connection& Connection::instance()
{
    static Connection singleton;
    return singleton;
}

Connection::Connection()
{
    m_db = QSqlDatabase::addDatabase("QODBC");
    m_db.setDatabaseName("GestionCentreFormation");
    m_db.setUserName("projet_cf");
    m_db.setPassword("Azzoe2026");
}

Connection::~Connection()
{
    close();
}

bool Connection::open()
{
    if (m_db.isOpen()) {
        return true;
    }

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        return false;
    }

    m_lastError.clear();
    return true;
}

void Connection::close()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool Connection::isOpen() const
{
    return m_db.isOpen();
}

QSqlDatabase Connection::database() const
{
    return m_db;
}

QString Connection::lastError() const
{
    return m_lastError;
}
