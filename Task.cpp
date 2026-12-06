#include "Task.h"

// Конструктор 1: только название 
Task::Task(const std::string& title)
    : Record(title), completed_(false) {}

// Конструктор 2: название + текст (галочка снята)
Task::Task(const std::string& title, const std::string& text)
    : Record(title, text), completed_(false) {}

// Конструктор 3: название + текст + статус (чтобы задачи сохранялись при закрытии программы)
Task::Task(const std::string& title, const std::string& text, bool completed)
    : Record(title, text), completed_(completed) {}

bool Task::isCompleted() const {
    return completed_;
}

void Task::setCompleted(bool completed) {
    completed_ = completed;
}

std::string Task::getType() const {
    return "Task";
}

std::string Task::display() const {
    std::string status = completed_ ? "[x]" : "[ ]";
    return status + " " + title_;
}