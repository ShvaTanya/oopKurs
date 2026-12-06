#include "MainWindow.h"
#include "Task.h"

#include <QInputDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow() {
    setWindowTitle(tr("Менеджер задач и заметок"));
    resize(760, 460);

    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* addButton = new QPushButton(tr("+ Задача"), central);
    list_ = new QListWidget(central);

    auto* layout = new QVBoxLayout(central);
    layout->addWidget(addButton);
    layout->addWidget(list_);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addTask);
}

void MainWindow::addTask() {
    bool accepted = false;
    const QString title = QInputDialog::getText(
        this,
        tr("Новая задача"),
        tr("Заголовок:"),
        QLineEdit::Normal,
        QString(),
        &accepted
    ).trimmed();

    if (!accepted || title.isEmpty()) {
        return;
    }

    ownedRecords_.push_back(make_unique<Task>(title.toStdString()));
    organizer_.addRecord(ownedRecords_.back().get());
    refreshList();
}

void MainWindow::refreshList() {
    list_->clear();

    for (const Record* record : organizer_.getRecords()) {
        list_->addItem(QString::fromStdString(record->display()));
    }
}