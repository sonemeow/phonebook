#pragma once
#include <QDialog>
#include "core/Contact.h"

class QLineEdit;
class QDateEdit;
class QCheckBox;
class QListWidget;
class QComboBox;
class QPushButton;

class ContactDialog : public QDialog {
    Q_OBJECT
public:
    explicit ContactDialog(QWidget* parent = nullptr);
    void setContact(const Contact& c);
    Contact contact() const;

private slots:
    void onAddPhone();
    void onRemovePhone();
    void onOk();

private:
    QLineEdit* m_lastName;
    QLineEdit* m_firstName;
    QLineEdit* m_middleName;
    QLineEdit* m_address;
    QCheckBox* m_hasBirthDate;
    QDateEdit* m_birthDate;
    QLineEdit* m_email;
    QListWidget* m_phones;
    QComboBox* m_phoneType;
    QPushButton* m_addPhoneBtn;
    QPushButton* m_removePhoneBtn;

    Contact m_result;
};