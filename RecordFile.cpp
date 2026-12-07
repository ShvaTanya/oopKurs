#include "RecordFile.h"
#include "Organizer.h"
#include "Task.h"
#include "Note.h"
#include <QFile>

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

bool readRecords(const QString& path,
                 vector<unique_ptr<Record>>& records,
                 QString& error) {
    QFile file(path);

    if (!file.exists()) {
        return true;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        error = file.errorString();
        return false;
    }

    QByteArray data = file.readAll();

    if (file.error() != QFileDevice::NoError) {
        error = file.errorString();
        return false;
    }

    QJsonDocument document = QJsonDocument::fromJson(data);

    if (!document.isArray()) {
        error = QStringLiteral("В файле ожидался список записей в формате JSON.");
        return false;
    }

    vector<unique_ptr<Record>> loadedRecords;
    QJsonArray items = document.array();

    for (const QJsonValue& value : items) {
        QJsonObject item = value.toObject();
        QJsonValue title = item.value(QStringLiteral("title"));
        QJsonValue text = item.value(QStringLiteral("text"));
        QString type = item.value(QStringLiteral("type")).toString();

        if (!title.isString() || !text.isString()) {
            error = QStringLiteral("У записи отсутствует заголовок или текст.");
            return false;
        }

        string recordTitle = title.toString().toStdString();
        string recordText = text.toString().toStdString();

        if (type == QStringLiteral("Task")) {
            QJsonValue completed = item.value(QStringLiteral("completed"));

            if (!completed.isBool()) {
                error = QStringLiteral("У задачи отсутствует состояние галочки.");
                return false;
            }

            loadedRecords.push_back(
                make_unique<Task>(recordTitle, recordText, completed.toBool())
            );
        } else if (type == QStringLiteral("Note")) {
            loadedRecords.push_back(make_unique<Note>(recordTitle, recordText));
        } else {
            error = QStringLiteral("В файле встретился неизвестный тип записи.");
            return false;
        }
    }

    records.swap(loadedRecords);
    return true;
}