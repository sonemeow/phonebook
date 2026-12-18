#pragma once
#include <QString>
#include <QDate>

class Validators {
public:
    static QString normalizeName(const QString& s);
    static bool isValidName(const QString& s);

    static QString normalizeEmail(const QString& s);
    static bool isValidEmail(const QString& s);

    static QString normalizePhone(const QString& s);
    static bool isValidPhone(const QString& s);

    static bool isValidBirthDate(const QDate& d);
};
