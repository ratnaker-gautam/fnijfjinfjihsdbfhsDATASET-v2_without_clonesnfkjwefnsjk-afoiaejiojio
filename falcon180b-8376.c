//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void draw() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void next() {
    int newBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                neighbors++;
            }
            if (i < SIZE - 1 && board[i + 1][j] == 1) {
                neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                neighbors++;
            }
            if (j < SIZE - 1 && board[i][j + 1] == 1) {
                neighbors++;
            }
            if (neighbors == 3) {
                newBoard[i][j] = 1;
            } else if (neighbors == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
    count++;
    if (count == 10) {
        init();
        count = 0;
    }
}

int main() {
    init();
    while (1) {
        draw();
        next();
        usleep(100000);
    }
    return 0;
}