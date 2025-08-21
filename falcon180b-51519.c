//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0
#define BORDER 0

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    srand(time(0));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0) {
                if (board[i - 1][j] == ALIVE) {
                    count++;
                }
            }
            if (i < ROWS - 1) {
                if (board[i + 1][j] == ALIVE) {
                    count++;
                }
            }
            if (j > 0) {
                if (board[i][j - 1] == ALIVE) {
                    count++;
                }
            }
            if (j < COLS - 1) {
                if (board[i][j + 1] == ALIVE) {
                    count++;
                }
            }
            if (board[i][j] == ALIVE) {
                if (count < 2) {
                    board[i][j] = DEAD;
                } else if (count > 3) {
                    board[i][j] = DEAD;
                } else {
                    board[i][j] = ALIVE;
                }
            } else {
                if (count == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    initBoard();
    int i, j, choice;
    do {
        printBoard();
        printf("Press any key to continue\n");
        getchar();
        nextGeneration();
    } while (1);
    return 0;
}