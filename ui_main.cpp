#include "MainWindow.h"

#include <QApplication>
#include <QDir>
#include <QLockFile>
#include <QMessageBox>
#include <QStandardPaths>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("oopKurs"));

    QString folder = QStandardPaths::writableLocation(
        QStandardPaths::AppLocalDataLocation
    );

    if (folder.isEmpty() || !QDir().mkpath(folder)) {
        QMessageBox::critical(
            nullptr,
            QStringLiteral("Ошибка"),
            QStringLiteral("Не удалось создать папку для записей.")
        );
        return 1;
    }

    QString filePath = QDir(folder).filePath(QStringLiteral("records.json"));

    QLockFile lock(filePath + QStringLiteral(".lock"));
    lock.setStaleLockTime(0);

    if (!lock.tryLock(0)) {
        QMessageBox::warning(
            nullptr,
            QStringLiteral("Ошибка"),
            QStringLiteral("Файл записей занят или недоступен.")
        );
        return 1;
    }

    MainWindow window(filePath);

    if (!window.loadRecords()) {
        return 1;
    }

    window.show();
    return app.exec();
}