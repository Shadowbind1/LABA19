#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <string.h>

#define MAXN 100

typedef struct {
    char title[100];
    char date[20];
    int hour;
    int minute;
    int duration;
    char genre[30];
    double budget;
} Cinema;

void task1();
void task2();
void task3();

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    int choice;

    do {
        printf("\nЛАБОРАТОРНАЯ РАБОТА 19\n");
        printf("1. Запись числа в файл\n");
        printf("2. Табулирование функции и запись в файл\n");
        printf("3. Запись структуры Киносеанс в файл\n");
        printf("0. Выход\n");
        printf("Выберите задание: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            task1();
            break;
        case 2:
            task2();
            break;
        case 3:
            task3();
            break;
        case 0:
            printf("Выход из программы.\n");
            break;
        default:
            printf("Неверный выбор!\n");
        }

    } while (choice != 0);

    return 0;
}

// Задание 1. Запись числа в файл
void task1()
{
    FILE* fp;
    int choice, number;

    printf("\n1. Записать число в новый файл\n");
    printf("2. Добавить 12,56 в существующий файл\n");
    printf("Выберите действие: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Введите целое число: ");
        scanf("%d", &number);

        fp = fopen("number.txt", "w");

        if (fp == NULL) {
            printf("Ошибка открытия файла!\n");
            return;
        }

        fprintf(fp, "%d\n", number);
        fclose(fp);

        printf("Число записано в файл number.txt\n");
    }
    else if (choice == 2) {
        fp = fopen("number.txt", "a");

        if (fp == NULL) {
            printf("Ошибка открытия файла!\n");
            return;
        }

        fprintf(fp, "12,56\n");
        fclose(fp);

        printf("Число 12,56 добавлено в файл.\n");
    }
    else {
        printf("Неверный выбор!\n");
    }
}

// Задание 2. Табулирование функции
void task2()
{
    FILE* fp;
    double a, b, h, x, y;
    int choice;

    printf("\nВведите начало интервала: ");
    scanf("%lf", &a);

    printf("Введите конец интервала: ");
    scanf("%lf", &b);

    printf("Введите шаг табулирования: ");
    scanf("%lf", &h);

    if (h <= 0 || a > b) {
        printf("Неверно задан интервал или шаг!\n");
        return;
    }

    printf("\n1. Записать в новый файл\n");
    printf("2. Добавить данные в существующий файл\n");
    printf("Выберите действие: ");
    scanf("%d", &choice);

    if (choice == 1) {
        fp = fopen("temp.txt", "w");
    }
    else if (choice == 2) {
        fp = fopen("temp.txt", "a");
    }
    else {
        printf("Неверный выбор!\n");
        return;
    }

    if (fp == NULL) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    fprintf(fp, "Табулирование функции:\n");
    fprintf(fp, "x\t\ty\n");

    for (x = a; x <= b + h / 2; x += h) {
        y = pow(2, x) - 2 * x * x - 1;

        printf("x = %.2lf\t y = %.2lf\n", x, y);
        fprintf(fp, "%.2lf\t%.2lf\n", x, y);
    }

    fclose(fp);

    printf("Результаты записаны в файл temp.txt\n");
}

// Задание 3. Запись структуры Киносеанс в файл
void task3()
{
    FILE* fp;
    Cinema films[MAXN];
    int n, i;

    printf("\nВведите количество киносеансов: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAXN) {
        printf("Неверное количество записей!\n");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("\nКиносеанс №%d\n", i + 1);

        printf("Название фильма: ");
        scanf(" %99[^\n]", films[i].title);

        printf("Дата сеанса: ");
        scanf("%19s", films[i].date);

        printf("Час начала: ");
        scanf("%d", &films[i].hour);

        printf("Минута начала: ");
        scanf("%d", &films[i].minute);

        printf("Продолжительность (минут): ");
        scanf("%d", &films[i].duration);

        printf("Жанр: ");
        scanf(" %29[^\n]", films[i].genre);

        printf("Бюджет: ");
        scanf("%lf", &films[i].budget);
    }

    fp = fopen("kinoseans.txt", "w");

    if (fp == NULL) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    fprintf(fp, "Список киносеансов\n\n");

    for (i = 0; i < n; i++) {
        fprintf(fp, "Киносеанс №%d\n", i + 1);
        fprintf(fp, "Название: %s\n", films[i].title);
        fprintf(fp, "Дата: %s\n", films[i].date);
        fprintf(fp, "Время: %02d:%02d\n",
            films[i].hour, films[i].minute);
        fprintf(fp, "Продолжительность: %d минут\n",
            films[i].duration);
        fprintf(fp, "Жанр: %s\n", films[i].genre);
        fprintf(fp, "Бюджет: %.2lf\n\n", films[i].budget);
    }

    fclose(fp);

    printf("\nДанные записаны в файл kinoseans.txt\n");
}