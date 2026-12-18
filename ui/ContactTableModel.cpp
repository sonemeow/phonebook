#include "ContactTableModel.h"

ContactTableModel::ContactTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

void ContactTableModel::setContacts(const QVector<Contact>& contacts) {
    beginResetModel();
    m_contacts = contacts;
    endResetModel();
}

int ContactTableModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : m_contacts.size();
}

int ContactTableModel::columnCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : ColumnCount;
}

static QString phoneTypeLabel(PhoneType t) {
    switch (t) {
        case PhoneType::Work:   return QStringLiteral("раб.");
        case PhoneType::Home:   return QStringLiteral("дом.");
        case PhoneType::Office: return QStringLiteral("служ.");
    }
    return QString();
}

QVariant ContactTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_contacts.size())
        return QVariant();

    const Contact& c = m_contacts[index.row()];

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case ColLastName:   return c.lastName;
            case ColFirstName:  return c.firstName;
            case ColMiddleName: return c.middleName;
            case ColAddress:    return c.address;
            case ColBirthDate:  return c.birthDate.isValid()
                                    ? c.birthDate.toString("dd.MM.yyyy")
                                    : QString();
            case ColEmail:      return c.email;
            case ColPhones: {
                QStringList parts;
                for (const PhoneNumber& p : c.phones)
                    parts << phoneTypeLabel(p.type) + ": " + p.number;
                return parts.join("; ");
            }
            case ColId:         return c.id;
        }
    }
    return QVariant();
}

QVariant ContactTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) return QVariant();
    if (orientation == Qt::Horizontal) {
        switch (section) {
            case ColLastName:   return QStringLiteral("Фамилия");
            case ColFirstName:  return QStringLiteral("Имя");
            case ColMiddleName: return QStringLiteral("Отчество");
            case ColAddress:    return QStringLiteral("Адрес");
            case ColBirthDate:  return QStringLiteral("Дата рожд.");
            case ColEmail:      return QStringLiteral("Email");
            case ColPhones:     return QStringLiteral("Телефоны");
            case ColId:         return QStringLiteral("ID");
        }
    }
    return QVariant();
}

const Contact& ContactTableModel::contactAt(int row) const {
    return m_contacts[row];
}