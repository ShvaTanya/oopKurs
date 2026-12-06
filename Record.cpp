#include "Record.h"

// Инициализация статического поля
int Record::totalRecords_ = 0;

// Конструктор 1: только заголовок
Record::Record(const std::string& title)
    : title_(title), text_() {
    ++totalRecords_;
}

// Конструктор 2: заголовок + текст
Record::Record(const std::string& title, const std::string& text)
    : title_(title), text_(text) {
    ++totalRecords_;
}

// Геттеры
const std::string& Record::getTitle() const {
    return title_;
}

const std::string& Record::getText() const {
    return text_;
}

// Статический метод
int Record::getLiveCount() {
    return totalRecords_;
}