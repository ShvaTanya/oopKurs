#pragma once

#include <string>
#include "Record.h"

using namespace std;

class Task : public Record {
private:
    bool completed_;

public:
    Task(const string& title);
    Task(const string& title, const string& text);
    Task(const string& title, const string& text, bool completed);

    bool isCompleted() const;
    void setCompleted(bool completed);

    string display() const override;
    string getType() const override;
};