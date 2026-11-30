#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <windows.h>

// Структура для хранения данных о поезде
struct Train {
    int number;           // № поезда
    char destination[100];// Направление
    int arrival_hour;     // Время прибытия (часы)
    int arrival_min;      // Время прибытия (минуты)
    int depart_hour;      // Время отбытия (часы)
    int depart_min;       // Время отбытия (минуты)
    float distance;       // Расстояние
};

int main() {
    // Настройка кодировки для русского языка
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    struct Train train; // Создаем одну переменную типа структуры

    // --- Заполнение полей структуры ---
    printf("--- Ввод данных о поезде ---\n");

    printf("Введите номер поезда: ");
    scanf("%d", &train.number);

    printf("Введите направление (город): ");
    scanf("%s", train.destination); // Читает строку без пробелов

    printf("Введите время отбытия (часы и минуты через пробел): ");
    scanf("%d %d", &train.depart_hour, &train.depart_min);

    printf("Введите время прибытия (часы и минуты через пробел): ");
    scanf("%d %d", &train.arrival_hour, &train.arrival_min);

    printf("Введите расстояние (км): ");
    scanf("%f", &train.distance);

    // --- Вывод данных на экран ---
    printf("\n--- Данные о поезде ---\n");
    printf("№ поезда: %d\n", train.number);
    printf("Направление: %s\n", train.destination);
    printf("Время отбытия: %02d:%02d\n", train.depart_hour, train.depart_min);
    printf("Время прибытия: %02d:%02d\n", train.arrival_hour, train.arrival_min);
    printf("Расстояние: %.1f км\n", train.distance);

    // --- Проверка: в пути более суток? ---
    // Переводим время в минуты
    int depart_total_min = train.depart_hour * 60 + train.depart_min;
    int arrival_total_min = train.arrival_hour * 60 + train.arrival_min;

    int travel_time_min = arrival_total_min - depart_total_min;

    // Если время прибытия меньше времени отбытия, значит, поезд ехал через ночь
    if (travel_time_min < 0) {
        travel_time_min += 24 * 60; // Добавляем сутки (1440 минут)
    }

    // 24 часа = 1440 минут. Проверяем, больше ли время в пути.
    if (travel_time_min > 1440) {
        printf("\n>>> ВНИМАНИЕ: Этот поезд находится в пути более суток! (Время в пути: %d ч. %d мин.)\n",
            travel_time_min / 60, travel_time_min % 60);
    }
    else {
        printf("\n>>> Поезд находится в пути менее суток. (Время в пути: %d ч. %d мин.)\n",
            travel_time_min / 60, travel_time_min % 60);
    }

    return 0;
}
