#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Создание пустого пространства внутри поля
void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Отрисовка игрового поля
void drawBoard(char viewBoard[SIZE][SIZE]) {
    printf("    ");
    for (int i = 0; i < SIZE; i++) {
        printf("%c ", 'A' + i);
    }
    printf("\n  +");
    for (int i = 0; i < SIZE * 2 + 1; i++) {
        printf("-");
    }
    printf("+\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d | ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", viewBoard[i][j]);
        }
        printf("|\n");
    }

    printf("  +");
    for (int i = 0; i < SIZE * 2 + 1; i++) {
        printf("-");
    }
    printf("+\n");
    printf("  +---------------------+\n");
    printf("  |  [ 228 ] СДАТЬСЯ    |\n");
    printf("  +---------------------+\n\n");
}

// Ввод строки
int inputRow(const char* text) {
    int number;
    printf("%s", text);
    if (scanf_s("%d", &number) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return -1;
    }
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    return number;
}

// Размещение одного корабля
int placeShip(char board[SIZE][SIZE], int str, int stl, int dir, int length) {
    int dr = (dir == 1) ? 1 : 0;
    int dc = (dir == 0) ? 1 : 0;

    if (str + dr * (length - 1) >= SIZE || stl + dc * (length - 1) >= SIZE) return 0;

    for (int i = -1; i <= length; i++) {
        for (int j = -1; j <= 1; j++) {
            int r = str + dr * i + (dr == 0 ? j : 0);
            int c = stl + dc * i + (dc == 0 ? j : 0);
            if (r >= 0 && r < SIZE && c >= 0 && c < SIZE && board[r][c] != ' ') {
                return 0;
            }
        }
    }

    for (int i = 0; i < length; i++) {
        board[str + dr * i][stl + dc * i] = '+';
    }
    return 1;
}

// Расстановка всего флота для игрока
void setupShips(char board[SIZE][SIZE], int ships[], int shipsCount, int playerNum) {
    if (playerNum == 1);
    printf("=== Координаты кораблей Игрока %d ===\n", playerNum);
    for (int i = 0; i < shipsCount; i++) {
        int placed = 0;
        while (placed == 0) {
            int str = rand() % SIZE;
            int stl = rand() % SIZE;
            int dir = rand() % 2;
            placed = placeShip(board, str, stl, dir, ships[i]);

            if (placed == 1 && playerNum == 1) {
                if (ships[i] == 1) {
                    printf("Корабль (1-палубный): строка %d, столбец %c\n", str, 'A' + stl);
                }
                else {
                    printf("Корабль (%d-палубный): строка %d, столбец %c (%s)\n",
                        ships[i], str, 'A' + stl, dir == 0 ? "горизонтально" : "вертикально");
                }
            }
        }
    }
    if (playerNum == 1) {
        printf("\n");
    }
}
// Проверка, потоплен ли корабль целиком
int isKilled(char board[SIZE][SIZE], char viewBoard[SIZE][SIZE], int str, int stl) {
    int dstr[] = { -1, 1, 0, 0 };
    int dstl[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        int r = str + dstr[i];
        int c = stl + dstl[i];
        while (r >= 0 && r < SIZE && c >= 0 && c < SIZE && board[r][c] == '+') {
            if (viewBoard[r][c] != 'X') {
                return 0;
            }
            r += dstr[i];
            c += dstl[i];
        }
    }
    return 1;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    // Поля для 1-го и 2-го игрока
    char board1[SIZE][SIZE], viewBoard1[SIZE][SIZE];
    char board2[SIZE][SIZE], viewBoard2[SIZE][SIZE];
    initBoard(board1); initBoard(viewBoard1);
    initBoard(board2); initBoard(viewBoard2);

    int ships[] = { 3, 2, 2, 1, 1 };
    int shipsCount = 5;
    int totalDecks1 = 9;
    int totalDecks2 = 9;

    // Расставляем корабли обоим игрокам
    setupShips(board1, ships, shipsCount, 1);
    setupShips(board2, ships, shipsCount, 2);

    int shots1 = 0, hits1 = 0;
    int shots2 = 0, hits2 = 0;
    int currentPlayer = 1; // Начинает Игрок 1

    // Игра идет, пока никто не подбил все палубы соперника
    while (hits1 < totalDecks2 && hits2 < totalDecks1) {
        // Выбираем поле соперника и статистику текущего игрока
        char (*targetBoard)[SIZE] = (currentPlayer == 1) ? board2 : board1;
        char (*targetView)[SIZE] = (currentPlayer == 1) ? viewBoard2 : viewBoard1;
        int* currentShots = (currentPlayer == 1) ? &shots1 : &shots2;
        int* currentHits = (currentPlayer == 1) ? &hits1 : &hits2;
        int* targetDecks = (currentPlayer == 1) ? &totalDecks2 : &totalDecks1;

        drawBoard(targetView);

        printf("[Игрок %d] ", currentPlayer);
        int str = inputRow("Строка от 0 до 9 (или 228 чтобы сдаться): ");

        if (str == 228) {
            printf("\nИгрок %d сдался!\n", currentPlayer);
            break;
        }
        if (str == 666) {
            int placed = 0;
            while (placed == 0) {
                int r = rand() % SIZE;
                int c = rand() % SIZE;
                if (targetView[r][c] == ' ') {
                    placed = placeShip(targetBoard, r, c, 0, 1);
                }
            }
            (*targetDecks)++;
            printf("\nБонус! Сопернику добавлен еще один 1-палубный корабль!\n\n");
            continue;
        }

        printf("Столбец от A до J (англ.): ");
        char colChar;
        if (scanf_s(" %c", &colChar, 1) != 1) {
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (colChar >= 'a' && colChar <= 'z') {
            colChar = colChar - ('a' - 'A');
        }
        int stl = colChar - 'A';

        if (str < 0 || str >= SIZE || stl < 0 || stl >= SIZE || targetView[str][stl] != ' ') {
            printf("Неверные координаты или вы сюда уже стреляли!\n\n");
            continue;
        }

        (*currentShots)++;

        if (targetBoard[str][stl] == '+') {
            targetView[str][stl] = 'X';
            (*currentHits)++;
            if (isKilled(targetBoard, targetView, str, stl)) {
                printf("Убил! Игрок %d стреляет еще раз!\n\n", currentPlayer);
            }
            else {
                printf("Попал! Игрок %d стреляет еще раз!\n\n", currentPlayer);
            }
            // Игрок попал — очередь не переходит, он стреляет снова
        }
        else {
            printf("Мимо! Ход переходит к другому игроку.\n\n");
            targetView[str][stl] = 'O';
            // Игрок промахнулся — меняем игрока
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }

    printf("\n=== ИТОГИ ИГРЫ ===\n");
    if (hits1 == totalDecks2) {
        drawBoard(viewBoard2);
        printf("Победил Игрок 1!\n");
    }
    else if (hits2 == totalDecks1) {
        drawBoard(viewBoard1);
        printf("Победил Игрок 2!\n");
    }

    printf("Игрок 1 -> Попаданий: %d | Промахов: %d\n", hits1, shots1 - hits1);
    printf("Игрок 2 -> Попаданий: %d | Промахов: %d\n", hits2, shots2 - hits2);
    return 0;
}
