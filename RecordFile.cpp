#include "RecordFile.h"
#include "Organizer.h"
#include "Task.h"

#include <QByteArray>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

bool writeRecords(const QString& path, const Organizer& organizer, QString& error) {
    QJsonArray records;

    for (const Record* record : organizer.getRecords()) {
        QJsonObject item;

        item.insert(QStringLiteral("type"),
                    QString::fromStdString(record->getType()));

        item.insert(QStringLiteral("title"),
                    QString::fromStdString(record->getTitle()));

        item.insert(QStringLiteral("text"),
                    QString::fromStdString(record->getText()));

        const Task* task = dynamic_cast<const Task*>(record);

        if (task != nullptr) {
            item.insert(QStringLiteral("completed"), task->isCompleted());
        }

        records.append(item);
    }

    QJsonDocument document(records);
    QByteArray data = document.toJson();

    QSaveFile file(path);

    if (!file.open(QIODevice::WriteOnly)) {
        error = file.errorString();
        return false;
    }

    if (file.write(data) != data.size()) {
        error = file.errorString();
        return false;
    }

    if (!file.commit()) {
        error = file.errorString();
        return false;
    }

    return true;
}