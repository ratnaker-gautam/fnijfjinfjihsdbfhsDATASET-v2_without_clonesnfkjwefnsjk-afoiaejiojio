//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void initBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", board[i][j] + '0');
        }
        printf("\n");
    }
}

void nextGeneration(char board[ROWS][COLS]) {
    int i, j, count;
    char newBoard[ROWS][COLS];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0 && board[i - 1][j]) count++;
            if (i < ROWS - 1 && board[i + 1][j]) count++;
            if (j > 0 && board[i][j - 1]) count++;
            if (j < COLS - 1 && board[i][j + 1]) count++;

            if (board[i][j] == 1 && (count == 2 || count == 3))
                newBoard[i][j] = 1;
            else if (board[i][j] == 0 && count == 3)
                newBoard[i][j] = 1;
            else
                newBoard[i][j] = 0;
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    char board[ROWS][COLS];
    int i, j;

    srand(time(NULL));
    initBoard(board);

    while (1) {
        system("clear");
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}