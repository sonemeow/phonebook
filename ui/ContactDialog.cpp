#include "ContactDialog.h"
#include "core/Validators.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QDateEdit>
#include <QCheckBox>
#include <QListWidget>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QLabel>

ContactDialog::ContactDialog(QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Контакт"));
    resize(420, 520);

    auto* form = new QFormLayout;

    m_lastName   = new QLineEdit(this);
    m_firstName  = new QLineEdit(this);
    m_middleName = new QLineEdit(this);
    m_address    = new QLineEdit(this);
    m_email      = new QLineEdit(this);

    m_hasBirthDate = new QCheckBox(QStringLiteral("Указать дату рождения"), this);
    m_birthDate = new QDateEdit(this);
    m_birthDate->setCalendarPopup(true);
    m_birthDate->setDisplayFormat(QStringLiteral("dd.MM.yyyy"));
    m_birthDate->setDate(QDate::currentDate().addYears(-20));
    m_birthDate->setMaximumDate(QDate::currentDate().addDays(-1));
    m_birthDate->setEnabled(false);

    form->addRow(QStringLiteral("Фамилия:"),  m_lastName);
    form->addRow(QStringLiteral("Имя:"),      m_firstName);
    form->addRow(QStringLiteral("Отчество:"), m_middleName);
    form->addRow(QStringLiteral("Адрес:"),    m_address);
    form->addRow(m_hasBirthDate);
    form->addRow(QStringLiteral("Дата рожд.:"), m_birthDate);
    form->addRow(QStringLiteral("Email:"),    m_email);

    m_phones = new QListWidget(this);
    m_phoneType = new QComboBox(this);
    m_phoneType->addItem(QStringLiteral("Рабочий"),  int(PhoneType::Work));
    m_phoneType->addItem(QStringLiteral("Домашний"), int(PhoneType::Home));
    m_phoneType->addItem(QStringLiteral("Служебный"), int(PhoneType::Office));
    m_addPhoneBtn = new QPushButton(QStringLiteral("+"), this);
    m_removePhoneBtn = new QPushButton(QStringLiteral("−"), this);

    auto* phoneRow = new QHBoxLayout;
    phoneRow->addWidget(m_phoneType);
    phoneRow->addWidget(m_addPhoneBtn);
    phoneRow->addWidget(m_removePhoneBtn);

    auto* phoneBlock = new QVBoxLayout;
    phoneBlock->addWidget(new QLabel(QStringLiteral("Телефоны:"), this));
    phoneBlock->addWidget(m_phones);
    phoneBlock->addLayout(phoneRow);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addLayout(phoneBlock);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    mainLayout->addWidget(buttons);

    connect(m_hasBirthDate, &QCheckBox::toggled, m_birthDate, &QDateEdit::setEnabled);
    connect(m_addPhoneBtn, &QPushButton::clicked, this, &ContactDialog::onAddPhone);
    connect(m_removePhoneBtn, &QPushButton::clicked, this, &ContactDialog::onRemovePhone);
    connect(buttons, &QDialogButtonBox::accepted, this, &ContactDialog::onOk);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void ContactDialog::setContact(const Contact& c) {
    m_result = c;
    m_lastName->setText(c.lastName);
    m_firstName->setText(c.firstName);
    m_middleName->setText(c.middleName);
    m_address->setText(c.address);
    if (c.birthDate.isValid()) {
        m_hasBirthDate->setChecked(true);
        m_birthDate->setDate(c.birthDate);
    }
    m_email->setText(c.email);

    m_phones->clear();
    for (const PhoneNumber& pn : c.phones) {
        const QString label = QStringLiteral("%1: %2")
            .arg(m_phoneType->itemText(int(pn.type)))
            .arg(pn.number);
        auto* item = new QListWidgetItem(label, m_phones);
        item->setData(Qt::UserRole, int(pn.type));
        item->setData(Qt::UserRole + 1, pn.number);
    }
}

Contact ContactDialog::contact() const {
    return m_result;
}

void ContactDialog::onAddPhone() {
    bool ok = false;
    const QString raw = QInputDialog::getText(this, QStringLiteral("Телефон"),
                                               QStringLiteral("Введите номер:"),
                                               QLineEdit::Normal, QString(), &ok);
    if (!ok || raw.trimmed().isEmpty()) return;
    if (!Validators::isValidPhone(raw)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Некорректный формат телефона."));
        return;
    }
    const QString normalized = Validators::normalizePhone(raw);
    const PhoneType type = static_cast<PhoneType>(m_phoneType->currentData().toInt());
    const QString label = QStringLiteral("%1: %2")
        .arg(m_phoneType->currentText()).arg(normalized);
    auto* item = new QListWidgetItem(label, m_phones);
    item->setData(Qt::UserRole, int(type));
    item->setData(Qt::UserRole + 1, normalized);
}

void ContactDialog::onRemovePhone() {
    delete m_phones->currentItem();
}

void ContactDialog::onOk() {
    const QString lastName   = Validators::normalizeName(m_lastName->text());
    const QString firstName  = Validators::normalizeName(m_firstName->text());
    const QString middleName = Validators::normalizeName(m_middleName->text());
    const QString address    = m_address->text().trimmed();
    const QString email      = Validators::normalizeEmail(m_email->text());

    if (!Validators::isValidName(lastName)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Некорректная фамилия."));
        return;
    }
    if (!Validators::isValidName(firstName)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Некорректное имя."));
        return;
    }
    if (!middleName.isEmpty() && !Validators::isValidName(middleName)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Некорректное отчество."));
        return;
    }
    if (!Validators::isValidEmail(email)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Некорректный email."));
        return;
    }
    if (m_phones->count() == 0) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Нужен хотя бы один телефон."));
        return;
    }
    if (m_hasBirthDate->isChecked() && !Validators::isValidBirthDate(m_birthDate->date())) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Дата рождения должна быть в прошлом."));
        return;
    }

    Contact c = m_result;
    c.lastName   = lastName;
    c.firstName  = firstName;
    c.middleName = middleName;
    c.address    = address;
    c.email      = email;
    c.birthDate  = m_hasBirthDate->isChecked() ? m_birthDate->date() : QDate();

    c.phones.clear();
    for (int i = 0; i < m_phones->count(); ++i) {
        QListWidgetItem* item = m_phones->item(i);
        PhoneNumber pn;
        pn.type   = static_cast<PhoneType>(item->data(Qt::UserRole).toInt());
        pn.number = item->data(Qt::UserRole + 1).toString();
        c.phones.append(pn);
    }

    m_result = c;
    accept();
}