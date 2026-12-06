#include "MainWindow.h"
#include "Note.h"
#include "Task.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow() {
    setWindowTitle(tr("Менеджер задач и заметок"));
    resize(760, 460);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QPushButton* addTaskButton = new QPushButton(tr("+ Задача"), central);
    QPushButton* addNoteButton = new QPushButton(tr("+ Заметка"), central);

    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addWidget(addTaskButton);
    buttons->addWidget(addNoteButton);
    buttons->addStretch();

    list_ = new QListWidget(central);
    textViewer_ = new QPlainTextEdit(central);
    textViewer_->setReadOnly(true);
    textViewer_->setPlaceholderText(tr("Выбери запись, чтобы увидеть её текст"));

    QHBoxLayout* body = new QHBoxLayout;
    body->addWidget(list_);
    body->addWidget(textViewer_);

    QVBoxLayout* layout = new QVBoxLayout(central);
    layout->addLayout(buttons);
    layout->addLayout(body, 1);

    connect(addTaskButton, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(addNoteButton, &QPushButton::clicked, this, &MainWindow::addNote);
    connect(list_, &QListWidget::currentRowChanged, this, &MainWindow::showText);
}

void MainWindow::addTask() {
    addRecord(true);
}

void MainWindow::addNote() {
    addRecord(false);
}

void MainWindow::addRecord(bool isTask) {
    QDialog dialog(this);

    if (isTask) {
        dialog.setWindowTitle(tr("Новая задача"));
    } else {
        dialog.setWindowTitle(tr("Новая заметка"));
    }

    dialog.resize(440, 290);

    QLineEdit* titleInput = new QLineEdit(&dialog);
    QPlainTextEdit* textInput = new QPlainTextEdit(&dialog);

    QDialogButtonBox* buttons = new QDialogButtonBox(&dialog);
    buttons->addButton(tr("Добавить"), QDialogButtonBox::AcceptRole);
    buttons->addButton(tr("Отмена"), QDialogButtonBox::RejectRole);

    QFormLayout* form = new QFormLayout(&dialog);
    form->addRow(tr("Заголовок"), titleInput);
    form->addRow(tr("Текст"), textInput);
    form->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    QString title;

    while (true) {
        titleInput->setFocus();

        if (dialog.exec() != QDialog::Accepted) {
            return;
        }

        title = titleInput->text().trimmed();

        if (!title.isEmpty()) {
            break;
        }

        QMessageBox::warning(this, tr("Пустой заголовок"), tr("Введи заголовок записи."));
    }

    const string recordTitle = title.toStdString();
    const string recordText = textInput->toPlainText().toStdString();

    if (isTask) {
        ownedRecords_.push_back(make_unique<Task>(recordTitle, recordText));
    } else {
        ownedRecords_.push_back(make_unique<Note>(recordTitle, recordText));
    }

    organizer_.addRecord(ownedRecords_.back().get());
    refreshList();
    list_->setCurrentRow(list_->count() - 1);
}

void MainWindow::refreshList() {
    list_->clear();

    for (const Record* record : organizer_.getRecords()) {
        list_->addItem(QString::fromStdString(record->display()));
    }
}

void MainWindow::showText(int row) {
    if (row < 0 || row >= organizer_.getRecordCount()) {
        textViewer_->clear();
        return;
    }

    const Record* record = organizer_.getRecords()[row];
    textViewer_->setPlainText(QString::fromStdString(record->getText()));
}