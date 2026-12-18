#pragma once
#include "Contact.h"
#include <QSqlDatabase>

class DbStorage {
public:
    DbStorage();
    ~DbStorage();

    bool open(const QString& dsn);
    QVector<Contact> loadAll();
    bool add(Contact& c);
    bool update(const Contact& c);
    bool remove(int id);

private:
    QSqlDatabase m_db;
    QString m_connectionName;
    bool ensureSchema();
};