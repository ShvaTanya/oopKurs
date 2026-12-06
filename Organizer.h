#pragma once
#include <vector>
#include "Record.h"

class Organizer {
private:
    std::vector<Record*> records_;  // агрегация: храним указатели, сами записи создаются в main

public:
    Organizer() = default;
    ~Organizer() = default;  // не удаляем записи — это агрегация

    // Добавление записи (принимает указатель на уже созданный объект)
    void addRecord(Record* record);
    
    void removeRecord(int index);
    
    // Переключение статуса задачи
    void toggleTaskCompleted(int index);
    
    // Геттеры
    const std::vector<Record*>& getRecords() const;
    int getRecordCount() const;
    
    // Демонстрация полиморфизма
    void displayAll() const;
};