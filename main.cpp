#include <QCoreApplication>
#include <QDebug>
#include "core/Validators.h"

static int failures = 0;

static void check(bool cond, const QString& label) {
    if (cond) {
        qDebug().noquote() << "  OK   " << label;
    } else {
        qDebug().noquote() << "  FAIL " << label;
        ++failures;
    }
}

static void testNames() {
    qDebug() << "== Names ==";
    check( Validators::isValidName("Иван"),               "Иван");
    check( Validators::isValidName("  Пётр  "),           "  Пётр   (trim)");
    check( Validators::isValidName("Анна-Мария"),         "Анна-Мария");
    check( Validators::isValidName("Жан Поль"),           "Жан Поль");
    check( Validators::isValidName("Иван2"),              "Иван2");
    check(!Validators::isValidName("-Иван"),              "-Иван");
    check(!Validators::isValidName("Иван-"),              "Иван-");
    check(!Validators::isValidName("Ив--ан"),             "Ив--ан");
    check(!Validators::isValidName("123Иван"),            "123Иван");
    check(!Validators::isValidName("Иван!"),              "Иван!");
    check(!Validators::isValidName("   "),                "   ");
}

static void testEmails() {
    qDebug() << "== Emails ==";
    check( Validators::isValidEmail("user1@mail"),        "user1@mail");
    check( Validators::isValidEmail("  user1 @ mail  "),  "user1 @ mail (normalize)");
    check(!Validators::isValidEmail("user@"),             "user@");
    check(!Validators::isValidEmail("@mail"),             "@mail");
    check(!Validators::isValidEmail("user.name@mail"),    "user.name@mail");
    check(!Validators::isValidEmail("пользователь@mail"), "кириллица в email");
    check(!Validators::isValidEmail("user@@mail"),        "user@@mail");
}

static void testPhones() {
    qDebug() << "== Phones ==";
    check( Validators::isValidPhone("+78121234567"),       "+78121234567");
    check( Validators::isValidPhone("88121234567"),        "88121234567");
    check( Validators::isValidPhone("+7(812)1234567"),     "+7(812)1234567");
    check( Validators::isValidPhone("8(812)1234567"),      "8(812)1234567");
    check( Validators::isValidPhone("+7(812)123-45-67"),   "+7(812)123-45-67");
    check( Validators::isValidPhone("8(812)123-45-67"),    "8(812)123-45-67");
    check(!Validators::isValidPhone("+7812123456"),        "слишком короткий");
    check(!Validators::isValidPhone("+781212345678"),      "слишком длинный");
    check(!Validators::isValidPhone("78121234567"),        "без +7/8");
    check(!Validators::isValidPhone("abc"),                "буквы");
}

static void testDates() {
    qDebug() << "== Dates ==";
    const QDate today = QDate::currentDate();
    check( Validators::isValidBirthDate(today.addDays(-1)), "вчера");
    check(!Validators::isValidBirthDate(today),             "сегодня");
    check(!Validators::isValidBirthDate(today.addDays(1)),  "завтра");
    check( Validators::isValidBirthDate(QDate(2000, 2, 29)),"29.02.2000");
    check(!Validators::isValidBirthDate(QDate(2001, 2, 29)),"29.02.2001");
    check(!Validators::isValidBirthDate(QDate(2000, 4, 31)),"31.04.2000");
    check(!Validators::isValidBirthDate(QDate()),           "пустая дата");
}

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);

    testNames();
    testEmails();
    testPhones();
    testDates();

    qDebug() << "== Summary ==";
    if (failures == 0) {
        qDebug() << "ALL TESTS PASSED";
        return 0;
    } else {
        qDebug() << failures << "TEST(S) FAILED";
        return 1;
    }
}