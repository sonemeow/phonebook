#pragma once
#include <QMainWindow>
#include "core/DbStorage.h"
#include "ui/ContactTableModel.h"

class QTableView;
class QLineEdit;
class QSortFilterProxyModel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(DbStorage* storage, QWidget* parent = nullptr);

private slots:
    void refresh();
    void onAdd();
    void onEdit();
    void onDelete();

private:
    DbStorage* m_storage;
    ContactTableModel* m_model;
    QSortFilterProxyModel* m_proxy;
    QTableView* m_table;
    QLineEdit* m_searchEdit;
};