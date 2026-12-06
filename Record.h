#pragma once

#include <string>

class Record {
protected:
    std::string title_;
    std::string text_;

public:
    // Перегрузка конструкторов
    Record(const std::string& title);
    Record(const std::string& title, const std::string& text);

    // Виртуальный деструктор
    virtual ~Record() = default;

    // Геттеры
    const std::string& getTitle() const;
    const std::string& getText() const;

    // Чисто виртуальные методы (полиморфизм)
    virtual std::string display() const = 0;
    virtual std::string getType() const = 0;

    // Статический метод (дополнительная технология ООП)
    static int getLiveCount();

private:
    static int totalRecords_;  // счётчик всех созданных записей
};