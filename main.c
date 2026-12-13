#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <math.h>

int task1();
int task1a();
int task2();
double f(double x);

int main() {
    setlocale(LC_CTYPE, "RUS");
    task1();
    task1a();
    task2();
    return 0;
}

int task1() {
    char fname[20] = "number.txt";
    FILE *out;
    puts("Создание файла");
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }
    fprintf(out, "%d\n", 5);
    fclose(out);
    return 1;
}

int task1a() {
    char fname[20] = "number.txt";
    FILE *out;
    puts("Добавление числа в файл");
    if ((out = fopen(fname, "a")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }
    fprintf(out, "%.2f\n", 12.56);
    fclose(out);
    return 1;
}

// Вариант 3
int task2() {
    char fname[20] = "temp.txt";
    FILE *out;
    double start, end, step;
    int choice;

    printf("Введите начало, конец и шаг табуляции > ");
    scanf("%lf %lf %lf", &start, &end, &step);
    if (start >= end || step <= 0) {
        printf("Начало должно быть меньше конца, а шаг больше 0\n");
        return 0;
    }

    printf("1 - запись в новый файл, 2 - дозапись в существующий > ");
    scanf("%d", &choice);
    if (choice == 1)
        out = fopen(fname, "wt");
    else if (choice == 2)
        out = fopen(fname, "at");
    else {
        printf("Нет такого действия\n");
        return 0;
    }
    if (out == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (double x = start; x <= end + step / 1000; x += step)
        fprintf(out, "x = %.3f ; y = %.4f\n", x, f(x));
    fclose(out);
    return 1;
}

// y = 1.8x^2 - sin(10x)
double f(double x) {
    return 1.8 * x * x - sin(10 * x);
}
