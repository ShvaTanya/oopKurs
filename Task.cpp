#include "Task.h"

Task::Task(const string& title)
    : Record(title), completed_(false) {}

Task::Task(const string& title, const string& text)
    : Record(title, text), completed_(false) {}

Task::Task(const string& title, const string& text, bool completed)
    : Record(title, text), completed_(completed) {}

bool Task::isCompleted() const {
    return completed_;
}

void Task::setCompleted(bool completed) {
    completed_ = completed;
}

string Task::getType() const {
    return "Task";
}

string Task::display() const {
    string status = completed_ ? "[x]" : "[ ]";
    return status + " " + title_;
}