//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0
#define NEIGHBOURS 8

int board[ROWS][COLS];
int nextboard[ROWS][COLS];
int count;

void initialize() {
    srand(time(0));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printboard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextgeneration() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (((i + k >= 0) && (i + k < ROWS)) && ((j + l >= 0) && (j + l < COLS))) {
                        alive += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j] == ALIVE) {
                nextboard[i][j] = alive < 2? DEAD : alive > 3? DEAD : ALIVE;
            } else {
                nextboard[i][j] = alive == 3? ALIVE : DEAD;
            }
        }
    }
}

void copyboard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = nextboard[i][j];
        }
    }
}

int main() {
    initialize();
    int x, y;
    printf("Enter starting position (row, column): ");
    scanf("%d %d", &x, &y);
    board[x][y] = ALIVE;
    printboard();
    while (1) {
        nextgeneration();
        copyboard();
        printboard();
        printf("\nPress any key to continue...\n");
        getchar();
    }
    return 0;
}