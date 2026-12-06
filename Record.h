#pragma once

#include <string>

using namespace std;

class Record {
protected:
    string title_;
    string text_;

public:
    Record(const string& title);
    Record(const string& title, const string& text);

    virtual ~Record() = default;

    const string& getTitle() const;
    const string& getText() const;

    void setContent(const string& title, const string& text);

    virtual string display() const = 0;
    virtual string getType() const = 0;

    static int getLiveCount();

private:
    static int totalRecords_;
};