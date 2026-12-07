#include "Record.h"

int Record::totalRecords_ = 0;

Record::Record(const string& title)
    : title_(title), text_() {
    ++totalRecords_;
}

Record::Record(const string& title, const string& text)
    : title_(title), text_(text) {
    ++totalRecords_;
}

const string& Record::getTitle() const {
    return title_;
}

const string& Record::getText() const {
    return text_;
}

int Record::getLiveCount() {
    return totalRecords_;
}

void Record::setContent(const string& title, const string& text) {
    title_ = title;
    text_ = text;
}