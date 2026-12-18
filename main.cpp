#include <QApplication>
#include <QMessageBox>
#include "ui/MainWindow.h"
#include "core/DbStorage.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    DbStorage storage;
    const QString dsn = QStringLiteral(
        "host=localhost port=5432 dbname=phonebook "
        "user=phonebook_user password=phonebook_pass");

    if (!storage.open(dsn)) {
        QMessageBox::critical(nullptr, QStringLiteral("Ошибка"),
                              QStringLiteral("Не удалось подключиться к PostgreSQL."));
        return 1;
    }

    MainWindow w(&storage);
    w.show();
    return app.exec();
}