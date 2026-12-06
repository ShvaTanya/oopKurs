#include "MainWindow.h"
#include "Note.h"
#include "Task.h"
#include "RecordFile.h"

#include <QCheckBox>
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

MainWindow::MainWindow(const QString& filePath)
    : filePath_(filePath) {
    setWindowTitle(tr("Менеджер задач и заметок"));
    resize(760, 460);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QPushButton* addTaskButton = new QPushButton(tr("+ Задача"), central);
    QPushButton* addNoteButton = new QPushButton(tr("+ Заметка"), central);
    editButton_ = new QPushButton(tr("Изменить"), central);
    removeButton_ = new QPushButton(tr("Удалить"), central);

    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addWidget(addTaskButton);
    buttons->addWidget(addNoteButton);
    buttons->addStretch();
    buttons->addWidget(editButton_);
    buttons->addWidget(removeButton_);

    list_ = new QListWidget(central);

    textViewer_ = new QPlainTextEdit(central);
    textViewer_->setReadOnly(true);
    textViewer_->setPlaceholderText(tr("Выбери запись, чтобы увидеть её текст"));

    completed_ = new QCheckBox(tr("Задача выполнена"), central);

    QVBoxLayout* details = new QVBoxLayout;
    details->addWidget(textViewer_, 1);
    details->addWidget(completed_);

    QHBoxLayout* body = new QHBoxLayout;
    body->addWidget(list_, 2);
    body->addLayout(details, 3);

    QVBoxLayout* layout = new QVBoxLayout(central);
    layout->addLayout(buttons);
    layout->addLayout(body, 1);

    connect(addTaskButton, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(addNoteButton, &QPushButton::clicked, this, &MainWindow::addNote);
    connect(editButton_, &QPushButton::clicked, this, &MainWindow::editRecord);
    connect(removeButton_, &QPushButton::clicked, this, &MainWindow::removeRecord);
    connect(completed_, &QCheckBox::clicked, this, &MainWindow::toggleCompleted);
    connect(list_, &QListWidget::currentRowChanged, this, &MainWindow::showRecord);

    showRecord(list_->currentRow());
}

void MainWindow::addTask() {
    addRecord(true);
}

void MainWindow::addNote() {
    addRecord(false);
}

bool MainWindow::recordDialog(const QString& caption, QString& title, QString& text) {
    QDialog dialog(this);
    dialog.setWindowTitle(caption);
    dialog.resize(440, 290);

    QLineEdit* titleInput = new QLineEdit(title, &dialog);
    QPlainTextEdit* textInput = new QPlainTextEdit(text, &dialog);

    QDialogButtonBox* buttons = new QDialogButtonBox(&dialog);
    buttons->addButton(tr("Сохранить"), QDialogButtonBox::AcceptRole);
    buttons->addButton(tr("Отмена"), QDialogButtonBox::RejectRole);

    QFormLayout* form = new QFormLayout(&dialog);
    form->addRow(tr("Заголовок"), titleInput);
    form->addRow(tr("Текст"), textInput);
    form->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    while (true) {
        titleInput->setFocus();

        if (dialog.exec() != QDialog::Accepted) {
            return false;
        }

        QString newTitle = titleInput->text().trimmed();

        if (!newTitle.isEmpty()) {
            title = newTitle;
            text = textInput->toPlainText();
            return true;
        }

        QMessageBox::warning(this, tr("Пустой заголовок"), tr("Введи заголовок записи."));
    }
}

void MainWindow::addRecord(bool isTask) {
    QString caption = tr("Новая заметка");

    if (isTask) {
        caption = tr("Новая задача");
    }

    QString title;
    QString text;

    if (!recordDialog(caption, title, text)) {
        return;
    }

    const string recordTitle = title.toStdString();
    const string recordText = text.toStdString();

    if (isTask) {
        ownedRecords_.push_back(make_unique<Task>(recordTitle, recordText));
    } else {
        ownedRecords_.push_back(make_unique<Note>(recordTitle, recordText));
    }

    organizer_.addRecord(ownedRecords_.back().get());
    refreshList(organizer_.getRecordCount() - 1);
    saveRecords();
}

void MainWindow::editRecord() {
    int row = list_->currentRow();

    if (row < 0) {
        return;
    }

    Record* record = organizer_.getRecords()[row];
    QString title = QString::fromStdString(record->getTitle());
    QString text = QString::fromStdString(record->getText());

    if (recordDialog(tr("Изменить запись"), title, text)) {
        record->setContent(title.toStdString(), text.toStdString());
        refreshList(row);
        saveRecords();
    }
}

void MainWindow::removeRecord() {
    int row = list_->currentRow();

    if (row < 0) {
        return;
    }

    QMessageBox::StandardButton answer = QMessageBox::question(
        this, tr("Удаление"), tr("Удалить выбранную запись?")
    );

    if (answer != QMessageBox::Yes) {
        return;
    }

    organizer_.removeRecord(row);
    ownedRecords_.erase(ownedRecords_.begin() + row);
    refreshList(row);
    saveRecords();
}

void MainWindow::toggleCompleted() {
    int row = list_->currentRow();

    if (row < 0) {
        return;
    }

    organizer_.toggleTaskCompleted(row);
    refreshList(row);
    saveRecords();
}

void MainWindow::refreshList(int row) {
    list_->clear();

    for (const Record* record : organizer_.getRecords()) {
        list_->addItem(QString::fromStdString(record->display()));
    }

    if (row >= list_->count()) {
        row = list_->count() - 1;
    }

    list_->setCurrentRow(row);
}

void MainWindow::showRecord(int row) {
    if (row < 0 || row >= organizer_.getRecordCount()) {
        textViewer_->clear();
        completed_->hide();
        editButton_->setEnabled(false);
        removeButton_->setEnabled(false);
        return;
    }

    editButton_->setEnabled(true);
    removeButton_->setEnabled(true);

    const Record* record = organizer_.getRecords()[row];
    textViewer_->setPlainText(QString::fromStdString(record->getText()));

    const Task* task = dynamic_cast<const Task*>(record);

    if (task != nullptr) {
        completed_->setChecked(task->isCompleted());
        completed_->show();
    } else {
        completed_->hide();
    }
}

void MainWindow::saveRecords() {
    QString error;

    if (!writeRecords(filePath_, organizer_, error)) {
        QMessageBox::warning(this, tr("Ошибка сохранения"), error);
    }
}

bool MainWindow::loadRecords() {
    QString error;

    if (!readRecords(filePath_, ownedRecords_, error)) {
        QMessageBox::critical(
            this, tr("Ошибка загрузки"), filePath_ + "\n" + error
        );
        return false;
    }

    for (const unique_ptr<Record>& record : ownedRecords_) {
        organizer_.addRecord(record.get());
    }

    refreshList(0);
    return true;
}