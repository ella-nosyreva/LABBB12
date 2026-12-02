#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>

#define COUNT 3
#define MIN_RAM 10
#define FILENAME "computers.txt"

struct Computer {
    char name[50];
    double frequency;
    int ram;
    int has_dvd;
    double price;
};

void print_computer(struct Computer c);
void print_computers_above_10(struct Computer c, int index, int* found);
int writefile(struct Computer c, const char* mode);

double get_double() {
    char buf[50];
    scanf(" %49s", buf);
    for (int i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == ',') buf[i] = '.';
    }
    return atof(buf);
}

int main() {

    struct Computer c1, c2, c3;
    int found = 0;
    int success;

    setlocale(LC_ALL, "RUS");
    printf("Программа учета компьютеров с записью в файл\n\n");

    printf("Ввод данных для записи 1:\n");
    printf("Введите название: "); scanf(" %[^\n]", c1.name);
    printf("Введите частоту (ГГц): "); c1.frequency = get_double();
    printf("Введите объём оперативной памяти (ГБ): "); scanf("%d", &c1.ram);
    printf("Наличие DVD ROM (1 - да, 0 - нет): "); scanf("%d", &c1.has_dvd);
    printf("Введите стоимость (руб): "); c1.price = get_double();
    while (getchar() != '\n');

    printf("\nВвод данных для записи 2:\n");
    printf("Введите название: "); scanf(" %[^\n]", c2.name);
    printf("Введите частоту (ГГц): "); c2.frequency = get_double();
    printf("Введите объём оперативной памяти (ГБ): "); scanf("%d", &c2.ram);
    printf("Наличие DVD ROM (1 - да, 0 - нет): "); scanf("%d", &c2.has_dvd);
    printf("Введите стоимость (руб): "); c2.price = get_double();
    while (getchar() != '\n');

    printf("\nВвод данных для записи 3:\n");
    printf("Введите название: "); scanf(" %[^\n]", c3.name);
    printf("Введите частоту (ГГц): "); c3.frequency = get_double();
    printf("Введите объём оперативной памяти (ГБ): "); scanf("%d", &c3.ram);
    printf("Наличие DVD ROM (1 - да, 0 - нет): "); scanf("%d", &c3.has_dvd);
    printf("Введите стоимость (руб): "); c3.price = get_double();
    while (getchar() != '\n');

    printf("\n--- Все записи ---\n");
    printf("\nЗапись 1:\n"); print_computer(c1);
    printf("\nЗапись 2:\n"); print_computer(c2);
    printf("\nЗапись 3:\n"); print_computer(c3);

    printf("\n--- Компьютеры с ОЗУ более %d ГБ ---\n", MIN_RAM);
    print_computers_above_10(c1, 1, &found);
    print_computers_above_10(c2, 2, &found);
    print_computers_above_10(c3, 3, &found);

    if (found == 0) {
        printf("Записей с ОЗУ более %d ГБ не найдено.\n", MIN_RAM);
    }

    printf("\nСохранение данных в файл...\n");

    success = writefile(c1, "w");
    if (success) success = writefile(c2, "a");
    if (success) success = writefile(c3, "a");

    if (success) {
        printf("Данные успешно записаны в файл %s\n", FILENAME);
    }
    else {
        printf("Произошла ошибка при записи в файл!\n");
    }

    return 0;
}

void print_computer(struct Computer c) {
    printf("  Название: %s\n", c.name);
    printf("  Частота: %.2lf ГГц\n", c.frequency);
    printf("  ОЗУ: %d ГБ\n", c.ram);
    printf("  DVD ROM: %s\n", c.has_dvd ? "Да" : "Нет");
    printf("  Стоимость: %.2lf руб\n", c.price);
}

void print_computers_above_10(struct Computer c, int index, int* found) {
    if (c.ram > MIN_RAM) {
        printf("\nЗапись %d:\n", index);
        print_computer(c);
        (*found)++;
    }
}

int writefile(struct Computer c, const char* mode) {
    FILE* out = fopen(FILENAME, mode);

    if (out == NULL) {
        return 0;
    }

    fprintf(out, "%s ; %.2lf ; %d ; %d ; %.2lf\n",
        c.name, c.frequency, c.ram, c.has_dvd, c.price);

    fclose(out);
    return 1;
}

//Acer Aspire 2,4 8 1 45000
//ASUS ROG 2,8 32 1 80000
//HP Pavilion 2,8 32 1 80000