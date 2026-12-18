#pragma once
#include <QString>
#include <QDate>
#include <QVector>

enum class PhoneType { Work, Home, Office };

struct PhoneNumber {
    PhoneType type = PhoneType::Work;
    QString number;
};

struct Contact {
    int id = 0;
    QString lastName;
    QString firstName;
    QString middleName;
    QString address;
    QDate birthDate;
    QString email;
    QVector<PhoneNumber> phones;

    bool isValid() const {
        return !firstName.isEmpty()
            && !lastName.isEmpty()
            && !email.isEmpty()
            && !phones.isEmpty();
    }
};