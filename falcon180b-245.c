//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define GENERATIONS 10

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
            printf("%c", board[i][j]? '*' : '.');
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
            if (i > 0 && board[i-1][j]) count++;
            if (i < ROWS-1 && board[i+1][j]) count++;
            if (j > 0 && board[i][j-1]) count++;
            if (j < COLS-1 && board[i][j+1]) count++;

            if (board[i][j]) {
                if (count == 2 || count == 3) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
            } else {
                if (count == 3) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);

    int i;
    for (i = 0; i < GENERATIONS; i++) {
        printBoard(board);
        nextGeneration(board);
    }

    return 0;
}