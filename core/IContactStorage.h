#pragma once
#include "Contact.h"
#include <QVector>

class IContactStorage {
public:
    virtual ~IContactStorage() = default;

    virtual bool open(const QString& source) = 0;
    virtual QVector<Contact> loadAll() = 0;
    virtual bool add(Contact& c) = 0;       // присваивает c.id
    virtual bool update(const Contact& c) = 0;
    virtual bool remove(int id) = 0;
};