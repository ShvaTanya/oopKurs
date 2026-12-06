#pragma once
#include "Record.h"

class Task : public Record {
private:
    bool completed_;  

public:
    // Перегрузка конструкторов (3 варианта) типа название заметки, либо +описание, либо галочка
    Task(const std::string& title);
    Task(const std::string& title, const std::string& text);
    Task(const std::string& title, const std::string& text = "");//параметр по умолчанию, чтобы можно было не писать текст после заголовка
    Task(const std::string& title, const std::string& text, bool completed);

    // Методы для работы с галочкой
    bool isCompleted() const;
    void setCompleted(bool completed);

    // Переопределение виртуальных методов (полиморфизм)
    std::string display() const override;
    std::string getType() const override;
};