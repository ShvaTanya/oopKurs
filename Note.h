#pragma once
#include "Record.h"

class Note : public Record {
public:
    // Конструкторы (заметке не нужна галочка)
    Note(const std::string& title);
    Note(const std::string& title, const std::string& text);
    Note(const std::string& title, const std::string& text = ""); //конструктор по умолчанию, чтобы не писать текст после заголовка, если не надо

    // Переопределение виртуальных методов
    std::string display() const override;
    std::string getType() const override;
};