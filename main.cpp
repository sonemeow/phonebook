#include <QCoreApplication>
#include <QTextStream>
#include <QDate>
#include "core/FileStorage.h"
#include "core/Validators.h"

static QTextStream in(stdin);
static QTextStream out(stdout);

static QString readLine(const QString& prompt) {
    out << prompt;
    out.flush();
    return in.readLine().trimmed();
}

static QString phoneTypeName(PhoneType t) {
    switch (t) {
        case PhoneType::Work:   return "рабочий";
        case PhoneType::Home:   return "домашний";
        case PhoneType::Office: return "служебный";
    }
    return "?";
}

static PhoneType parsePhoneType(int n) {
    switch (n) {
        case 2:  return PhoneType::Home;
        case 3:  return PhoneType::Office;
        default: return PhoneType::Work;
    }
}

static void printContact(const Contact& c) {
    out << "  #" << c.id << " " << c.lastName << " " << c.firstName;
    if (!c.middleName.isEmpty()) out << " " << c.middleName;
    out << "\n      email: " << c.email;
    if (!c.address.isEmpty()) out << ", адрес: " << c.address;
    if (c.birthDate.isValid())
        out << ", дата рожд.: " << c.birthDate.toString("dd.MM.yyyy");
    out << "\n      телефоны:";
    for (const PhoneNumber& p : c.phones)
        out << " [" << phoneTypeName(p.type) << ": " << p.number << "]";
    out << "\n";
}

static Contact readContactFields() {
    Contact c;
    c.lastName   = Validators::normalizeName(readLine("Фамилия: "));
    c.firstName  = Validators::normalizeName(readLine("Имя: "));
    c.middleName = Validators::normalizeName(readLine("Отчество (Enter — пропустить): "));
    c.address    = readLine("Адрес (Enter — пропустить): ");

    QString bd = readLine("Дата рождения dd.MM.yyyy (Enter — пропустить): ");
    if (!bd.isEmpty())
        c.birthDate = QDate::fromString(bd, "dd.MM.yyyy");

    c.email = Validators::normalizeEmail(readLine("Email: "));

    while (true) {
        QString ph = readLine("Телефон (рабочий; Enter — закончить): ");
        if (ph.isEmpty()) break;
        if (!Validators::isValidPhone(ph)) {
            out << "  Некорректный телефон. Попробуйте ещё раз.\n";
            continue;
        }
        PhoneNumber pn;
        pn.type   = PhoneType::Work;
        pn.number = Validators::normalizePhone(ph);
        c.phones.append(pn);
    }
    return c;
}

static bool validateContact(const Contact& c) {
    if (!Validators::isValidName(c.lastName))   { out << "Ошибка: фамилия.\n";   return false; }
    if (!Validators::isValidName(c.firstName))  { out << "Ошибка: имя.\n";       return false; }
    if (!c.middleName.isEmpty() && !Validators::isValidName(c.middleName))
        { out << "Ошибка: отчество.\n"; return false; }
    if (!Validators::isValidEmail(c.email))     { out << "Ошибка: email.\n";     return false; }
    if (c.phones.isEmpty())                     { out << "Ошибка: нужен хотя бы 1 телефон.\n"; return false; }
    if (c.birthDate.isValid() && !Validators::isValidBirthDate(c.birthDate))
        { out << "Ошибка: дата рождения должна быть в прошлом.\n"; return false; }
    return true;
}

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);

    FileStorage storage;
    if (!storage.open("contacts.json")) {
        out << "Не удалось открыть contacts.json\n";
        return 1;
    }

    while (true) {
        out << "\n=== Телефонный справочник ===\n"
            << "1. Показать все\n"
            << "2. Добавить\n"
            << "3. Найти\n"
            << "4. Удалить по id\n"
            << "0. Выход\n";
        QString choice = readLine("> ");

        if (choice == "0") break;

        if (choice == "1") {
            const auto all = storage.loadAll();
            if (all.isEmpty()) { out << "Список пуст.\n"; continue; }
            for (const Contact& c : all) printContact(c);
        }
        else if (choice == "2") {
            Contact c = readContactFields();
            if (!validateContact(c)) continue;
            if (storage.add(c)) out << "Добавлен контакт #" << c.id << "\n";
            else                out << "Не удалось сохранить.\n";
        }
        else if (choice == "3") {
            QString q = readLine("Поиск (по ФИО/email/телефону): ").toLower();
            const auto all = storage.loadAll();
            bool found = false;
            for (const Contact& c : all) {
                bool match = c.lastName.toLower().contains(q)
                          || c.firstName.toLower().contains(q)
                          || c.middleName.toLower().contains(q)
                          || c.email.toLower().contains(q);
                for (const PhoneNumber& p : c.phones)
                    if (p.number.contains(q)) match = true;
                if (match) { printContact(c); found = true; }
            }
            if (!found) out << "Ничего не найдено.\n";
        }
        else if (choice == "4") {
            int id = readLine("id для удаления: ").toInt();
            if (storage.remove(id)) out << "Удалён #" << id << "\n";
            else                    out << "Не найден.\n";
        }
        else {
            out << "Неизвестная команда.\n";
        }
        out.flush();
    }
    out << "До свидания.\n";
    return 0;
}