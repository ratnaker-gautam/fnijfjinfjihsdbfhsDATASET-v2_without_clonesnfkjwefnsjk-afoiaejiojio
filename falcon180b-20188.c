//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define NEIGHBOR_COUNT 8

int board[SIZE][SIZE];

void initializeBoard() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int newX = x + i;
            int newY = y + j;
            if (newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE) {
                count += board[newX][newY];
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2) {
                    board[i][j] = 0;
                } else if (neighbors > 3) {
                    board[i][j] = 0;
                } else {
                    board[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    initializeBoard();
    int generation = 0;
    while (1) {
        printBoard();
        printf("\nGeneration %d\n", generation);
        nextGeneration();
        generation++;
        if (generation == 500)
            break;
    }
    return 0;
}