#pragma once

#include <memory>
#include <vector>
#include <QMainWindow>
#include "Organizer.h"

using namespace std;

class QListWidget;
class QPlainTextEdit;

class MainWindow : public QMainWindow {
public:
    MainWindow();

private:
    vector<unique_ptr<Record>> ownedRecords_;
    Organizer organizer_;

    QListWidget* list_;
    QPlainTextEdit* textViewer_;

    void addTask();
    void addNote();
    void addRecord(bool isTask);
    void refreshList();
    void showText(int row);
};