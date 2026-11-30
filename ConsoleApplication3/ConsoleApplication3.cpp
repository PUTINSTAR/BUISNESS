#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <locale.h>
#include <stdlib.h>

#define SIZE 9
char array1[SIZE][SIZE]; // тайное поле: тут стоят корабли (второй игрок его не видит)
char array2[SIZE][SIZE]; // поле для стрельбы: его видит второй игрок

struct Ship {
    int length;
    int row;
    int col;
    bool isHorizontal;
};

void drawShip(struct Ship s) {
    for (int i = 0; i < s.length; i++) {
        if (s.isHorizontal)
            array1[s.row][s.col + i] = '#';
        else
            array1[s.row + i][s.col] = '#';
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    struct Ship ships[3];
    int direction;
    int vsego_palub = 0;

    printf("ИГРОК 1: Расставьте корабли (Игрок 2 не смотрит!)\n\n");

    for (int i = 0; i < 3; i++) {
        printf("Длина корабля: ");
        scanf("%d", &ships[i].length);

        printf("Строка: ");
        scanf("%d", &ships[i].row);

        printf("Столбец: ");
        scanf("%d", &ships[i].col);

        printf("Горизонтально? (1 - да, 2 - нет): ");
        scanf("%d", &direction);

        ships[i].row--;
        ships[i].col--;
        ships[i].isHorizontal = (direction == 1);
        vsego_palub += ships[i].length;
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            array1[i][j] = '.';
            array2[i][j] = '.';
        }
    }

    for (int i = 0; i < 3; i++) {
        drawShip(ships[i]);
    }

    system("cls");
    printf("ИГРОК 2: Пора стрелять!\n\n");

    int stroka, stolbec;
    int popadaniya = 0;

    while (popadaniya < vsego_palub) {
        printf("  ВАШИ ВЫСТРЕЛЫ:\n");
        printf("  1 2 3 4 5 6 7 8 9\n");
        printf("  -----------------\n");

        for (int i = 0; i < SIZE; i++) {
            printf("%d|", i + 1);
            for (int j = 0; j < SIZE; j++) {
                printf("%c ", array2[i][j]);
            }
            printf("\n");
        }

        printf("\nКуда стреляем? (строка и столбец через пробел): ");
        scanf("%d %d", &stroka, &stolbec);

        stroka--;
        stolbec--;

        if (stroka < 0 || stroka >= SIZE || stolbec < 0 || stolbec >= SIZE) {
            printf("Мимо поля! Введите числа от 1 до 9.\n\n");
            continue;
        }

        if (array1[stroka][stolbec] == '#') {
            printf("ПОПАЛ!\n\n");
            array1[stroka][stolbec] = 'X';
            array2[stroka][stolbec] = 'X';
            popadaniya++;
        }
        else if (array2[stroka][stolbec] == 'X' || array2[stroka][stolbec] == '*') {
            printf("Сюда уже стреляли!\n\n");
        }
        else {
            printf("МИМО!\n\n");
            array2[stroka][stolbec] = '*';
        }
    }

    printf("ПОБЕДА! Все вражеские корабли потоплены!\n");
    return 0;
}

