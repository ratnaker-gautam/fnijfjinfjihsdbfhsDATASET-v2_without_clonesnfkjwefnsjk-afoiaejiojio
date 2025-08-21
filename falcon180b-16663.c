//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBORS 8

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
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int i, int j) {
    int count = 0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            if ((x + i) >= 0 && (x + i) < SIZE && (y + j) >= 0 && (y + j) < SIZE) {
                if (board[(i + x) / 2][(j + y) / 2] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 1; i < SIZE - 1; i++) {
        for (j = 1; j < SIZE - 1; j++) {
            int neighbors = countNeighbors(i, j);
            if (neighbors < 2 || neighbors > 3) {
                board[i][j] = 0;
            } else if (neighbors == 3 && board[i][j] == 0) {
                board[i][j] = 1;
            } else if (neighbors == 2 || neighbors == 3 && board[i][j] == 1) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    while (1) {
        printBoard();
        nextGeneration();
        printf("\nPress any key to continue...\n");
        getchar();
    }
    return 0;
}