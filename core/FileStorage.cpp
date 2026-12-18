#include "FileStorage.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

bool FileStorage::open(const QString& path) {
    m_path = path;
    m_contacts.clear();
    m_nextId = 1;

    QFile f(path);
    if (!f.exists()) {
        // файла ещё нет — создадим пустой при первом save()
        return true;
    }
    if (!f.open(QIODevice::ReadOnly)) return false;

    QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    f.close();
    if (!doc.isArray()) return true;

    for (const QJsonValue& v : doc.array()) {
        QJsonObject o = v.toObject();
        Contact c;
        c.id         = o["id"].toInt();
        c.lastName   = o["lastName"].toString();
        c.firstName  = o["firstName"].toString();
        c.middleName = o["middleName"].toString();
        c.address    = o["address"].toString();
        if (o.contains("birthDate") && o["birthDate"].isString())
            c.birthDate = QDate::fromString(o["birthDate"].toString(), Qt::ISODate);
        c.email      = o["email"].toString();

        for (const QJsonValue& pv : o["phones"].toArray()) {
            QJsonObject po = pv.toObject();
            PhoneNumber pn;
            pn.type   = static_cast<PhoneType>(po["type"].toInt());
            pn.number = po["number"].toString();
            c.phones.append(pn);
        }
        m_contacts.append(c);
        if (c.id >= m_nextId) m_nextId = c.id + 1;
    }
    return true;
}

QVector<Contact> FileStorage::loadAll() {
    return m_contacts;
}

bool FileStorage::add(Contact& c) {
    c.id = m_nextId++;
    m_contacts.append(c);
    return save();
}

bool FileStorage::update(const Contact& c) {
    int idx = indexById(c.id);
    if (idx < 0) return false;
    m_contacts[idx] = c;
    return save();
}

bool FileStorage::remove(int id) {
    int idx = indexById(id);
    if (idx < 0) return false;
    m_contacts.removeAt(idx);
    return save();
}

int FileStorage::indexById(int id) const {
    for (int i = 0; i < m_contacts.size(); ++i)
        if (m_contacts[i].id == id) return i;
    return -1;
}

bool FileStorage::save() {
    QJsonArray arr;
    for (const Contact& c : m_contacts) {
        QJsonObject o;
        o["id"]         = c.id;
        o["lastName"]   = c.lastName;
        o["firstName"]  = c.firstName;
        o["middleName"] = c.middleName;
        o["address"]    = c.address;
        if (c.birthDate.isValid())
            o["birthDate"] = c.birthDate.toString(Qt::ISODate);
        o["email"]      = c.email;

        QJsonArray phones;
        for (const PhoneNumber& pn : c.phones) {
            QJsonObject po;
            po["type"]   = static_cast<int>(pn.type);
            po["number"] = pn.number;
            phones.append(po);
        }
        o["phones"] = phones;
        arr.append(o);
    }

    QFile f(m_path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    f.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    f.close();
    return true;
} 