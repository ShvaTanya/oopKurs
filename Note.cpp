#include "Note.h"

Note::Note(const std::string& title)
    : Record(title) {}

Note::Note(const std::string& title, const std::string& text)
    : Record(title, text) {}

std::string Note::getType() const {
    return "Note";
}

std::string Note::display() const {
    return "Note: " + title_;
}