//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

int board[SIZE][SIZE];

void initBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j, count;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                count++;
            }
            if (i < SIZE - 1 && board[i + 1][j] == 1) {
                count++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                count++;
            }
            if (j < SIZE - 1 && board[i][j + 1] == 1) {
                count++;
            }
            if (board[i][j] == 1 && count < 2) {
                board[i][j] = 0;
            }
            if (board[i][j] == 0 && count == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    for (i = 0; i < 10; i++) {
        nextGeneration();
        printBoard();
        printf("\n");
    }
    return 0;
}