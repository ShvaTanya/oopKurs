#pragma once

#include <memory>
#include <vector>
#include <QMainWindow>
#include "Organizer.h"

using namespace std;

class QListWidget;

class MainWindow : public QMainWindow {
public:
    MainWindow();

private:
    vector<unique_ptr<Record>> ownedRecords_;
    Organizer organizer_;
    QListWidget* list_;

    void addTask();
    void refreshList();
};