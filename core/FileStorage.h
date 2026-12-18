#pragma once
#include "IContactStorage.h"

class FileStorage : public IContactStorage {
public:
    bool open(const QString& path) override;
    QVector<Contact> loadAll() override;
    bool add(Contact& c) override;
    bool update(const Contact& c) override;
    bool remove(int id) override;

private:
    QString m_path;
    QVector<Contact> m_contacts;
    int m_nextId = 1;

    bool save();
    int indexById(int id) const;
};