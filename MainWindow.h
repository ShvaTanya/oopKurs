#pragma once

#include <memory>
#include <vector>
#include <QMainWindow>
#include <QString>
#include "Organizer.h"

using namespace std;

class QCheckBox;
class QListWidget;
class QPlainTextEdit;
class QPushButton;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(const QString& filePath);
    bool loadRecords();

private:
    vector<unique_ptr<Record>> ownedRecords_;
    Organizer organizer_;
    QString filePath_;

    QListWidget* list_;
    QPlainTextEdit* textViewer_;
    QCheckBox* completed_;
    QPushButton* editButton_;
    QPushButton* removeButton_;

    void addTask();
    void addNote();
    void addRecord(bool isTask);
    void editRecord();
    void removeRecord();
    void toggleCompleted();

    bool recordDialog(const QString& caption, QString& title, QString& text);
    void refreshList(int row);
    void showRecord(int row);

    void saveRecords();
};