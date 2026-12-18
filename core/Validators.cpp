#include "Validators.h"
#include <QRegularExpression>

QString Validators::normalizeName(const QString& s) {
    return s.trimmed().simplified();
}

bool Validators::isValidName(const QString& raw) {
    const QString s = normalizeName(raw);
    if (s.isEmpty()) return false;

    static const QRegularExpression re(
        "^[A-Za-zА-Яа-яЁё]([A-Za-zА-Яа-яЁё0-9 \\-]*[A-Za-zА-Яа-яЁё0-9])?$");

    if (!re.match(s).hasMatch()) return false;
    if (s.startsWith('-') || s.endsWith('-')) return false;
    if (s.contains("--")) return false;
    return true;
}

QString Validators::normalizeEmail(const QString& s) {
    QString t = s.trimmed();
    const int at = t.indexOf('@');
    if (at < 0) return t;
    const QString user   = t.left(at).trimmed();
    const QString domain = t.mid(at + 1).trimmed();
    return user + "@" + domain;
}

bool Validators::isValidEmail(const QString& raw) {
    const QString s = normalizeEmail(raw);
    static const QRegularExpression re("^[A-Za-z0-9]+@[A-Za-z0-9]+$");
    return re.match(s).hasMatch();
}

QString Validators::normalizePhone(const QString& s) {
    QString t = s.trimmed();
    t.remove(' ').remove('-').remove('(').remove(')');
    return t;
}

bool Validators::isValidPhone(const QString& raw) {
    const QString digits = normalizePhone(raw);
    static const QRegularExpression re("^(\\+7|8)\\d{10}$");
    return re.match(digits).hasMatch();
}

bool Validators::isValidBirthDate(const QDate& d) {
    if (!d.isValid()) return false;
    if (d >= QDate::currentDate()) return false;
    return true;
}