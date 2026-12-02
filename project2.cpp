#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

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

    char board[SIZE][SIZE];
    char viewBoard[SIZE][SIZE];
    initBoard(board);
    initBoard(viewBoard);

    int ships[] = { 3, 2, 2, 1, 1 };
    int shipsCount = 5;
    int totalDecks = 9;
    printf(" === Координты кораблей ===\n ");
    for (int i = 0; i < shipsCount; i++) {
        int placed = 0;
        while (placed == 0) {
            int str = rand() % SIZE;
            int stl = rand() % SIZE;
            int dir = rand() % 2;
            placed = placeShip(board, str, stl, dir, ships[i]);
           
            if (placed == 1) {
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
   
        
    
    int shots=0;
    int hits = 0;
    while (hits < totalDecks) {
        drawBoard(viewBoard);
        int str = inputRow("Строка от 0 до 9 (или 228 чтобы сдаться): ");

        if (str == 228) {
            printf("\nВы сдались!\n");
            break;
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

        if (str < 0 || str >= SIZE || stl < 0 || stl >= SIZE || viewBoard[str][stl] != ' ') {
            printf("Неверные координаты или вы сюда уже стреляли!\n\n");
            continue;
        }

        if (board[str][stl] == '+') {
            shots++;
            viewBoard[str][stl] = 'X';
            hits++;
            if (isKilled(board, viewBoard, str, stl)) {
                printf("Убил!\n\n");
            }
            else {
                printf("Попал!\n\n");
            }
        }
        else {
            printf("Мимо!\n\n");
            viewBoard[str][stl] = 'O';
           
        }
    }

    if (hits == totalDecks) {
        drawBoard(viewBoard);
        printf("Победа!\n");
    }
    else {
        printf("Игра окончена. Подбито палуб: %d из %d.\n", hits, totalDecks);
    }
    printf("Попаданий: %d | Промахов: %d\n", hits, shots - hits);
    return 0;
}
