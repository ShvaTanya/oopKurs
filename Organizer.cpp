#include "Organizer.h"
#include "Task.h"
#include "Note.h"
#include <iostream>

using namespace std;

void Organizer::addRecord(Record* record) {
    if (record != nullptr) {
        records_.push_back(record);
    }
}

void Organizer::removeRecord(int index) {
    if (index >= 0 && index < static_cast<int>(records_.size())) {
        records_.erase(records_.begin() + index);
    }
}

void Organizer::toggleTaskCompleted(int index) {
    if (index >= 0 && index < static_cast<int>(records_.size())) {
        Record* rec = records_[index];
        if (rec->getType() == "Task") {
            Task* task = static_cast<Task*>(rec);
            task->setCompleted(!task->isCompleted());
        }
    }
}

const vector<Record*>& Organizer::getRecords() const {
    return records_;
}

int Organizer::getRecordCount() const {
    return static_cast<int>(records_.size());
}

void Organizer::displayAll() const {
    cout << " Все записи:\n";
    for (Record* rec : records_) {
        cout << "[" << rec->getType() << "] " << rec->display() << "\n";
    }
    cout << "Всего записей: " << getRecordCount() << "\n";
}