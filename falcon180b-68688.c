//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define TRUE 1
#define FALSE 0

int board[SIZE][SIZE];

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void draw() {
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

void next() {
    int i, j, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int live = 0;
            if (board[i][j] == 1) {
                live = 1;
            }
            if ((board[(i + 1) % SIZE][j] == 1 && board[i][j] == 0) || (board[(i - 1) % SIZE][j] == 1 && board[i][j] == 0)) {
                live++;
            }
            if ((board[i][(j + 1) % SIZE] == 1 && board[i][j] == 0) || (board[i][(j - 1) % SIZE] == 1 && board[i][j] == 0)) {
                live++;
            }
            if (live == 3) {
                board[i][j] = 1;
            } else if (live == 2) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    draw();
    while (1) {
        next();
        draw();
        getchar();
    }
    return 0;
}