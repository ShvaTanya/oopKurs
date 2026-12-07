#pragma once

#include <string>
#include "Record.h"

using namespace std;

class Note : public Record {
public:
    Note(const string& title);
    Note(const string& title, const string& text);

    string display() const override;
    string getType() const override;
};