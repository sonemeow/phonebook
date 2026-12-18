#pragma once
#include <QAbstractTableModel>
#include "core/Contact.h"

class ContactTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    enum Column {
        ColLastName = 0,
        ColFirstName,
        ColMiddleName,
        ColAddress,
        ColBirthDate,
        ColEmail,
        ColPhones,
        ColId,
        ColumnCount
    };

    explicit ContactTableModel(QObject* parent = nullptr);

    void setContacts(const QVector<Contact>& contacts);
    const QVector<Contact>& contacts() const { return m_contacts; }
    const Contact& contactAt(int row) const;

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

private:
    QVector<Contact> m_contacts;
};