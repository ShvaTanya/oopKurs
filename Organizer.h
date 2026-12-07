#pragma once

#include <vector>
#include "Record.h"

using namespace std;

class Organizer {
private:
    vector<Record*> records_;

public:
    Organizer() = default;
    ~Organizer() = default;

    void addRecord(Record* record);
    void removeRecord(int index);
    void toggleTaskCompleted(int index);

    const vector<Record*>& getRecords() const;
    int getRecordCount() const;

    void displayAll() const;
};