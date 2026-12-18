#include "DbStorage.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>
#include <QDate>
#include <QMetaType>

DbStorage::DbStorage() {
    m_connectionName = QStringLiteral("phonebook_conn");
}

DbStorage::~DbStorage() {
    if (m_db.isOpen()) m_db.close();
    m_db = QSqlDatabase();
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool DbStorage::open(const QString& dsn) {
    m_db = QSqlDatabase::addDatabase(QStringLiteral("QPSQL"), m_connectionName);
    const QStringList parts = dsn.split(' ', Qt::SkipEmptyParts);
    for (const QString& p : parts) {
        const int eq = p.indexOf('=');
        if (eq < 0) continue;
        const QString k = p.left(eq);
        const QString v = p.mid(eq + 1);
        if (k == "host")     m_db.setHostName(v);
        else if (k == "port")     m_db.setPort(v.toInt());
        else if (k == "dbname")   m_db.setDatabaseName(v);
        else if (k == "user")     m_db.setUserName(v);
        else if (k == "password") m_db.setPassword(v);
    }
    if (!m_db.open()) {
        qWarning() << "DB open error:" << m_db.lastError().text();
        return false;
    }
    return ensureSchema();
}

bool DbStorage::ensureSchema() {
    QSqlQuery q(m_db);
    if (!q.exec(QStringLiteral(
            "CREATE TABLE IF NOT EXISTS contacts ("
            "id SERIAL PRIMARY KEY,"
            "last_name TEXT NOT NULL,"
            "first_name TEXT NOT NULL,"
            "middle_name TEXT,"
            "address TEXT,"
            "birth_date DATE,"
            "email TEXT NOT NULL)"))) {
        qWarning() << "CREATE contacts error:" << q.lastError().text();
        return false;
    }
    if (!q.exec(QStringLiteral(
            "CREATE TABLE IF NOT EXISTS phones ("
            "id SERIAL PRIMARY KEY,"
            "contact_id INT NOT NULL REFERENCES contacts(id) ON DELETE CASCADE,"
            "type INT NOT NULL,"
            "number TEXT NOT NULL)"))) {
        qWarning() << "CREATE phones error:" << q.lastError().text();
        return false;
    }
    return true;
}

QVector<Contact> DbStorage::loadAll() {
    QVector<Contact> result;
    QSqlQuery q(m_db);
    q.exec(QStringLiteral(
        "SELECT id, last_name, first_name, middle_name, address, birth_date, email "
        "FROM contacts ORDER BY id"));
    while (q.next()) {
        Contact c;
        c.id         = q.value(0).toInt();
        c.lastName   = q.value(1).toString();
        c.firstName  = q.value(2).toString();
        c.middleName = q.value(3).toString();
        c.address    = q.value(4).toString();
        const QVariant bd = q.value(5);
        if (!bd.isNull() && bd.isValid())
            c.birthDate = bd.toDate();
        c.email      = q.value(6).toString();
        result.append(c);
    }
    QSqlQuery pq(m_db);
    pq.exec(QStringLiteral("SELECT contact_id, type, number FROM phones ORDER BY id"));
    while (pq.next()) {
        const int cid = pq.value(0).toInt();
        PhoneNumber pn;
        pn.type   = static_cast<PhoneType>(pq.value(1).toInt());
        pn.number = pq.value(2).toString();
        for (Contact& c : result) {
            if (c.id == cid) { c.phones.append(pn); break; }
        }
    }
    return result;
}

bool DbStorage::add(Contact& c) {
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral(
        "INSERT INTO contacts (last_name, first_name, middle_name, address, birth_date, email) "
        "VALUES (:ln, :fn, :mn, :addr, :bd, :email) RETURNING id"));
    q.bindValue(":ln", c.lastName);
    q.bindValue(":fn", c.firstName);
    q.bindValue(":mn", c.middleName);
    q.bindValue(":addr", c.address);
    if (c.birthDate.isValid())
        q.bindValue(":bd", c.birthDate);
    else
        q.bindValue(":bd", QVariant(QMetaType(QMetaType::QDate)));
    q.bindValue(":email", c.email);
    if (!q.exec()) {
        qWarning() << "insert contact error:" << q.lastError().text();
        return false;
    }
    q.next();
    c.id = q.value(0).toInt();

    for (const PhoneNumber& pn : c.phones) {
        QSqlQuery pq(m_db);
        pq.prepare(QStringLiteral(
            "INSERT INTO phones (contact_id, type, number) VALUES (:cid, :type, :num)"));
        pq.bindValue(":cid", c.id);
        pq.bindValue(":type", static_cast<int>(pn.type));
        pq.bindValue(":num", pn.number);
        if (!pq.exec()) return false;
    }
    return true;
}

bool DbStorage::update(const Contact& c) {
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral(
        "UPDATE contacts SET last_name=:ln, first_name=:fn, middle_name=:mn, "
        "address=:addr, birth_date=:bd, email=:email WHERE id=:id"));
    q.bindValue(":ln", c.lastName);
    q.bindValue(":fn", c.firstName);
    q.bindValue(":mn", c.middleName);
    q.bindValue(":addr", c.address);
    if (c.birthDate.isValid())
        q.bindValue(":bd", c.birthDate);
    else
        q.bindValue(":bd", QVariant(QMetaType(QMetaType::QDate)));
    q.bindValue(":email", c.email);
    q.bindValue(":id", c.id);
    if (!q.exec()) return false;

    QSqlQuery del(m_db);
    del.prepare(QStringLiteral("DELETE FROM phones WHERE contact_id=:id"));
    del.bindValue(":id", c.id);
    if (!del.exec()) return false;

    for (const PhoneNumber& pn : c.phones) {
        QSqlQuery pq(m_db);
        pq.prepare(QStringLiteral(
            "INSERT INTO phones (contact_id, type, number) VALUES (:cid, :type, :num)"));
        pq.bindValue(":cid", c.id);
        pq.bindValue(":type", static_cast<int>(pn.type));
        pq.bindValue(":num", pn.number);
        if (!pq.exec()) return false;
    }
    return true;
}

bool DbStorage::remove(int id) {
    QSqlQuery q(m_db);
    q.prepare(QStringLiteral("DELETE FROM contacts WHERE id=:id"));
    q.bindValue(":id", id);
    return q.exec();
}