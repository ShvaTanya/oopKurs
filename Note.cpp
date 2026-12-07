#include "Note.h"

Note::Note(const string& title)
    : Record(title) {}

Note::Note(const string& title, const string& text)
    : Record(title, text) {}

string Note::getType() const {
    return "Note";
}

string Note::display() const {
    return "Note: " + title_;
}