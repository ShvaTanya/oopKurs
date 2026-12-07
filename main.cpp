#include <iostream>
#include <vector>
#include "Record.h"
#include "Task.h"
#include "Note.h"
#include "Organizer.h"

using namespace std;

int main() {
    cout << "=== ЗАПУСК МЕНЕДЖЕРА ЗАДАЧ ===\n\n";

    Organizer organizer;

    Task task1("Сдать курсовую", "Доделать ООП часть и проверить код");
    Task task2("Купить продукты");
    Note note1("Идеи для проекта", "1. Менеджер задач\n2. Использовать Qt\n3. Сдать вовремя");
    Note note2("Пароль от Wi-Fi", "SuperSecret123");

    organizer.addRecord(&task1);
    organizer.addRecord(&task2);
    organizer.addRecord(&note1);
    organizer.addRecord(&note2);

    cout << "--- Пользователь отмечает первую задачу как выполненную ---\n";
    organizer.toggleTaskCompleted(0);

    cout << "--- Пользователь удаляет заметку с паролем ---\n";
    organizer.removeRecord(3);

    cout << "\n=== ТЕКУЩИЙ СПИСОК ЗАПИСЕЙ ===\n";
    organizer.displayAll();

    cout << "\n=== СТАТИСТИКА ===\n";
    cout << "Всего записей создано за время работы программы: "
         << Record::getLiveCount() << "\n";
    cout << "Записей сейчас в списке: "
         << organizer.getRecordCount() << "\n";

    cout << "\n=== ЗАВЕРШЕНИЕ РАБОТЫ ===\n";

    return 0;
}