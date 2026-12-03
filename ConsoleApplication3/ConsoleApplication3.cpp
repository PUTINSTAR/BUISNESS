#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <windows.h>

#define FIELD_SIZE 9 // размер игрового поля 9x9

// Структура, описывающая один корабль
struct Ship {
    int length;        // длина корабля (количество палуб)
    int row;           // начальная строка (0..8)
    int col;           // начальный столбец (0..8)
    bool isHorizontal; // направление: true - горизонтально, false - вертикально
};

// Функция перевода русской буквы (а-и / А-И) в индекс столбца (0..8)
int getColIndex(char c) {
    const char* lower = "абвгдежзи";
    const char* upper = "АБВГДЕЖЗИ";
    for (int i = 0; i < FIELD_SIZE; i++) {
        if (c == lower[i] || c == upper[i]) {
            return i;
        }
    }
    return -1; // если введена неверная буква
}

// Функция проверки: не выходит ли корабль за границы поля 9x9
bool proverka(struct Ship s) {
    int r = s.row;
    int c = s.col;
    for (int i = 0; i < s.length; i++) {
        if (s.isHorizontal) c = s.col + i;
        else r = s.row + i;

        if (r < 0 || r >= FIELD_SIZE || c < 0 || c >= FIELD_SIZE) return false;
    }
    return true;
}

// Функция отрисовки корабля на игровом поле (ставит символы '#')
void drawShip(char array[FIELD_SIZE][FIELD_SIZE], struct Ship s) {
    for (int i = 0; i < s.length; i++) {
        if (s.isHorizontal) array[s.row][s.col + i] = '#';
        else array[s.row + i][s.col] = '#';
    }
}

int main() {
    // Настройка кодировки Windows-1251 для корректного ввода и вывода русских букв
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Поля и переменные Игрока 1
    char array1[FIELD_SIZE][FIELD_SIZE];
    char array2[FIELD_SIZE][FIELD_SIZE];
    struct Ship ships1[3];
    int vsego_palub1 = 0;
    int popadaniya1 = 0;

    // Поля и переменные Игрока 2
    char array3[FIELD_SIZE][FIELD_SIZE];
    char array4[FIELD_SIZE][FIELD_SIZE];
    struct Ship ships2[3];
    int vsego_palub2 = 0;
    int popadaniya2 = 0;

    int direction;
    char bukva;

    // Заполняем все 4 игровых поля точками (пустая вода)
    for (int i = 0; i < FIELD_SIZE; i++) {
        for (int j = 0; j < FIELD_SIZE; j++) {
            array1[i][j] = '.';
            array2[i][j] = '.';
            array3[i][j] = '.';
            array4[i][j] = '.';
        }
    }

    // РАССТАНОВКА КОРАБЛЕЙ ИГРОКА 1
    printf("ИГРОК 1: Расставьте корабли (Игрок 2 не смотрит!)\n\n");
    for (int i = 0; i < 3; i++) {
        printf("Длина корабля: ");
        scanf("%d", &ships1[i].length);
        printf("Столбец (буква а-и): ");
        scanf(" %c", &bukva);
        printf("Строка (цифра 1-9): ");
        scanf("%d", &ships1[i].row);
        printf("Горизонтально? (1 - да, 2 - нет): ");
        scanf("%d", &direction);

        ships1[i].row--;
        ships1[i].col = getColIndex(bukva);
        ships1[i].isHorizontal = (direction == 1);

        if (!proverka(ships1[i])) {
            printf("\nОшибка! Неверные координаты или корабль вышел за границу поля. Попробуйте снова.\n\n");
            i--;
            continue;
        }

        vsego_palub1 += ships1[i].length;
        drawShip(array1, ships1[i]);

        printf("\n    а б в г д е ж з и\n");
        for (int r = 0; r < FIELD_SIZE; r++) {
            printf("%d | ", r + 1);
            for (int c = 0; c < FIELD_SIZE; c++) {
                printf("%c ", array1[r][c]);
            }
            printf("|\n");
        }
        printf("\n");
    }

    system("pause");
    system("cls");

    // РАССТАНОВКА КОРАБЛЕЙ ИГРОКА 2
    printf("ИГРОК 2: Расставьте корабли (Игрок 1 не смотрит!)\n\n");
    for (int i = 0; i < 3; i++) {
        printf("Длина корабля: ");
        scanf("%d", &ships2[i].length);
        printf("Столбец (буква а-и): ");
        scanf(" %c", &bukva);
        printf("Строка (цифра 1-9): ");
        scanf("%d", &ships2[i].row);
        printf("Горизонтально? (1 - да, 2 - нет): ");
        scanf("%d", &direction);

        ships2[i].row--;
        ships2[i].col = getColIndex(bukva);
        ships2[i].isHorizontal = (direction == 1);

        if (!proverka(ships2[i])) {
            printf("\nОшибка! Неверные координаты или корабль вышел за границу поля. Попробуйте снова.\n\n");
            i--;
            continue;
        }

        vsego_palub2 += ships2[i].length;
        drawShip(array3, ships2[i]);

        printf("\n    а б в г д е ж з и\n");
        for (int r = 0; r < FIELD_SIZE; r++) {
            printf("%d | ", r + 1);
            for (int c = 0; c < FIELD_SIZE; c++) {
                printf("%c ", array3[r][c]);
            }
            printf("|\n");
        }
        printf("\n");
    }

    system("pause");
    system("cls");

    // ОСНОВНОЙ ЦИКЛ БОЯ
    int stroka, stolbec;
    int hod = 1;

    while (popadaniya1 < vsego_palub2 && popadaniya2 < vsego_palub1) {
        // ХОД ИГРОКА 1
        if (hod == 1) {
            printf("ХОД ИГРОКА 1! ВАШИ ВЫСТРЕЛЫ (X - попал, 0 - мимо):\n");
            printf("    а б в г д е ж з и\n");
            printf("  -------------------\n");
            for (int i = 0; i < FIELD_SIZE; i++) {
                printf("%d | ", i + 1);
                for (int j = 0; j < FIELD_SIZE; j++) {
                    printf("%c ", array2[i][j]);
                }
                printf("|\n");
            }

            // Ввод координат выстрела
            printf("\nКуда стреляем? (например а1): ");
            scanf(" %c%d", &bukva, &stroka);

            stroka--;
            stolbec = getColIndex(bukva);
            system("cls");

            // Проверка границ поля и повторного выстрела
            if (stroka < 0 || stroka >= FIELD_SIZE || stolbec < 0 || stolbec >= FIELD_SIZE) {
                printf("МИМО ПОЛЯ! Попробуйте еще раз.\n\n");
                continue;
            }
            if (array2[stroka][stolbec] == 'X' || array2[stroka][stolbec] == '0') {
                printf("Вы уже стреляли в эту клетку! Выберите другую.\n\n");
                continue;
            }

            // Обработка попадания или промаха
            if (array3[stroka][stolbec] == '#') {
                printf("ИГРОК 1: ПОПАЛ! Стреляйте еще раз.\n\n");
                array3[stroka][stolbec] = 'X';
                array2[stroka][stolbec] = 'X';
                popadaniya1++;
            }
            else {
                printf("ИГРОК 1: МИМО! Переход хода к Игроку 2.\n\n");
                array2[stroka][stolbec] = '0';
                hod = 2;
            }
        }
        // ХОД ИГРОКА 2
        else {
            printf("ХОД ИГРОКА 2! ВАШИ ВЫСТРЕЛЫ (X - попал, 0 - мимо):\n");
            printf("    а б в г д е ж з и\n");
            printf("  -------------------\n");
            for (int i = 0; i < FIELD_SIZE; i++) {
                printf("%d | ", i + 1);
                for (int j = 0; j < FIELD_SIZE; j++) {
                    printf("%c ", array4[i][j]);
                }
                printf("|\n");
            }

            // Ввод координат выстрела
            printf("\nКуда стреляем? (например а1): ");
            scanf(" %c%d", &bukva, &stroka);

            stroka--;
            stolbec = getColIndex(bukva);
            system("cls");

            // Проверка границ поля и повторного выстрела
            if (stroka < 0 || stroka >= FIELD_SIZE || stolbec < 0 || stolbec >= FIELD_SIZE) {
                printf("МИМО ПОЛЯ! Попробуйте еще раз.\n\n");
                continue;
            }
            if (array4[stroka][stolbec] == 'X' || array4[stroka][stolbec] == '0') {
                printf("Вы уже стреляли в эту клетку! Выберите другую.\n\n");
                continue;
            }

            // Обработка попадания или промаха
            if (array1[stroka][stolbec] == '#') {
                printf("ИГРОК 2: ПОПАЛ! Стреляйте еще раз.\n\n");
                array1[stroka][stolbec] = 'X';
                array4[stroka][stolbec] = 'X';
                popadaniya2++;
            }
            else {
                printf("ИГРОК 2: МИМО! Переход хода к Игроку 1.\n\n");
                array4[stroka][stolbec] = '0';
                hod = 1;
            }
        }
    }

    // Объявление победителя
    if (popadaniya1 == vsego_palub2) {
        printf("ПОЗДРАВЛЯЕМ! ПОБЕДИЛ ИГРОК 1!\n");
    }
    else {
        printf("ПОЗДРАВЛЯЕМ! ПОБЕДИЛ ИГРОК 2!\n");
    }

    system("pause");
    return 0;
}
