#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10


void ship(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

//отрисовка поля
void drawBoard(char board[SIZE][SIZE], char viewBoard[SIZE][SIZE]) {
    printf("    ");
    for (int i = 0; i < SIZE; i++) {
        printf("%c ", 'A' + i);
    }
    printf("\n");

    printf("  +");
    for (int i = 0; i < SIZE * 2 + 1; i++) {

        printf("-");
    }
    printf("+\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d | ", i);
        for (int j = 0; j < SIZE; j++) {
            char c = viewBoard[i][j];
            if (c == ' ' && board[i][j] == '+') {
                c = '+';   
            }
            printf("%c ", c);
        }
        printf("|\n");
    }

    printf("  +");
    for (int i = 0; i < SIZE * 2 + 1; i++) {
        printf("-");
    }
    printf("+\n");
}

int input(const char* text) {
    int number;
    printf("%s", text);
    if (scanf_s("%d", &number) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return -1;
    }
    return number;
}


int placeShip(char board[SIZE][SIZE], int str, int stl, int dir, int length) {
    int dr = (dir == 1) ? 1 : 0;
    int dc = (dir == 0) ? 1 : 0;

    if (str + dr * (length - 1) >= SIZE || stl + dc * (length - 1) >= SIZE) return 0;

    // проверяем клетки корабля и всё вокруг них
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


int kill(char board[SIZE][SIZE], char viewBoard[SIZE][SIZE], int str, int stl) {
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
    int str, stl, dir;
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));
    char board[SIZE][SIZE];      // поле с настоящими кораблями
    char viewBoard[SIZE][SIZE];  // поле выстрелов игрока
    ship(board);
    ship(viewBoard);

    int ships[] = { 3, 2, 2, 1, 1 };
    int shipsCount = 5;

    // Случайная расстановка кораблей
    for (int i = 0; i < shipsCount; i++) {
        int placed = 0;
        while (placed == 0) {
            str = rand() % SIZE;
            stl = rand() % SIZE;
            dir = rand() % 2;

            placed = placeShip(board, str, stl, dir, ships[i]);
        }
    }

    int hits = 0;
    while (hits < 9) {
        drawBoard(board, viewBoard);

        str = input("строка от 0 до 9: ");

        printf("столбец от A до J (англ.): ");
        char colChar;
        if (scanf_s(" %c", &colChar, 1) != 1) {
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (colChar >= 'a' && colChar <= 'z') {
            colChar = colChar - ('a' - 'A');
        }

        stl = colChar - 'A';

        if (str < 0 || str >= SIZE || stl < 0 || stl >= SIZE || viewBoard[str][stl] != ' ') {
            printf("неверные координаты (проверьте английскую раскладку!)\n");
            continue;
        }

        if (board[str][stl] == '+') {
            viewBoard[str][stl] = 'X';
            hits++;

            if (kill(board, viewBoard, str, stl)) {
                printf("Убил!\n");
            }
            else {
                printf("Попал!\n");
            }
        }
        else {
            printf("Мимо!\n");
            viewBoard[str][stl] = 'O';
        }
    }

    drawBoard(board, viewBoard);
    printf("Победа!\n");
    return 0;
}

