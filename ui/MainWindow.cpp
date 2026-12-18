#include "MainWindow.h"
#include "ui/ContactDialog.h"
#include <QTableView>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QSortFilterProxyModel>
#include <QMessageBox>

MainWindow::MainWindow(DbStorage* storage, QWidget* parent)
    : QMainWindow(parent), m_storage(storage) {
    setWindowTitle(QStringLiteral("Телефонный справочник"));
    resize(1100, 600);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* topRow = new QHBoxLayout;
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Поиск по ФИО / email / телефону..."));
    auto* addBtn = new QPushButton(QStringLiteral("Добавить"), this);
    auto* editBtn = new QPushButton(QStringLiteral("Редактировать"), this);
    auto* delBtn = new QPushButton(QStringLiteral("Удалить"), this);
    topRow->addWidget(m_searchEdit, 1);
    topRow->addWidget(addBtn);
    topRow->addWidget(editBtn);
    topRow->addWidget(delBtn);

    m_model = new ContactTableModel(this);
    m_proxy = new QSortFilterProxyModel(this);
    m_proxy->setSourceModel(m_model);
    m_proxy->setFilterKeyColumn(-1);
    m_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);

    m_table = new QTableView(this);
    m_table->setModel(m_proxy);
    m_table->setSortingEnabled(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnHidden(ContactTableModel::ColId, true);
    m_table->verticalHeader()->setVisible(false);

    layout->addLayout(topRow);
    layout->addWidget(m_table, 1);
    setCentralWidget(central);

    connect(m_searchEdit, &QLineEdit::textChanged, m_proxy, &QSortFilterProxyModel::setFilterFixedString);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDelete);

    refresh();
}

void MainWindow::refresh() {
    m_model->setContacts(m_storage->loadAll());
}

void MainWindow::onAdd() {
    ContactDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    Contact c = dlg.contact();
    if (!m_storage->add(c)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Не удалось сохранить контакт."));
        return;
    }
    refresh();
}

void MainWindow::onEdit() {
    const QModelIndex proxyIdx = m_table->currentIndex();
    if (!proxyIdx.isValid()) return;
    const QModelIndex srcIdx = m_proxy->mapToSource(proxyIdx);
    const Contact& orig = m_model->contactAt(srcIdx.row());

    ContactDialog dlg(this);
    dlg.setContact(orig);
    if (dlg.exec() != QDialog::Accepted) return;
    Contact updated = dlg.contact();
    updated.id = orig.id;
    if (!m_storage->update(updated)) {
        QMessageBox::warning(this, QStringLiteral("Ошибка"),
                             QStringLiteral("Не удалось обновить контакт."));
        return;
    }
    refresh();
}

void MainWindow::onDelete() {
    const QModelIndex proxyIdx = m_table->currentIndex();
    if (!proxyIdx.isValid()) return;
    const QModelIndex srcIdx = m_proxy->mapToSource(proxyIdx);
    const Contact& orig = m_model->contactAt(srcIdx.row());
    if (QMessageBox::question(this, QStringLiteral("Удаление"),
                              QStringLiteral("Удалить контакт \"%1 %2\"?")
                                  .arg(orig.lastName, orig.firstName))
        != QMessageBox::Yes)
        return;
    m_storage->remove(orig.id);
    refresh();
}