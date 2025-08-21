//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define TRUE 1
#define FALSE 0

int board[SIZE][SIZE];
int next[SIZE][SIZE];

void initBoard(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (x < SIZE - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y < SIZE - 1 && board[x][y + 1] == 1) {
        count++;
    }
    next[x][y] = count;
}

void updateBoard(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                if (next[i][j] < 2) {
                    next[i][j] = 0;
                } else if (next[i][j] > 3) {
                    next[i][j] = 0;
                } else {
                    next[i][j] = 1;
                }
            } else {
                if (next[i][j] == 3) {
                    next[i][j] = 1;
                } else {
                    next[i][j] = 0;
                }
            }
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = next[i][j];
        }
    }
}

int main(void) {
    srand(time(NULL));
    initBoard();
    while (TRUE) {
        printBoard();
        updateBoard();
        usleep(100 * 1000);
    }
    return 0;
}