#include <iostream>
#include <vector>
#include "Record.h"
#include "Task.h"
#include "Note.h"

int main() {
    // 1. Создаём объекты на стеке (используем разные конструкторы)
    Task task1("Сдать отчёт", "Загрузить PDF на сайт");       // Конструктор 2
    Task task2("Купить продукты");                             // Конструктор 1
    Note note1("Идея для курсовой", "Сделать менеджер задач"); // Конструктор 2
    Note note2("Пароль от Wi-Fi");                             // Конструктор 1

    // Отметим первую задачу как выполненную
    task1.setCompleted(true);

    // 2. Демонстрация статического счётчика
    std::cout << "=== Статистика ===\n";
    std::cout << "Всего записей создано: " << Record::getLiveCount() << "\n\n";

    // 3. ПОЛИМОРФИЗМ: собираем разные объекты в один вектор указателей на базовый тип
    std::vector<Record*> records;
    records.push_back(&task1);
    records.push_back(&task2);
    records.push_back(&note1);
    records.push_back(&note2);

    // 4. Полиморфный обход
    std::cout << "=== Список записей ===\n";
    for (Record* rec : records) {
        // Вызываем виртуальные методы. 
        // Программа САМА понимает, какой объект лежит по указателю!
        std::cout << "[" << rec->getType() << "] " << rec->display() << "\n";
    }

    return 0;
}