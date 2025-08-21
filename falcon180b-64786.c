//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBORS 8

int board[SIZE][SIZE];

void initBoard() {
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
            int nx = (x + i + SIZE) % SIZE;
            int ny = (y + j + SIZE) % SIZE;
            count += board[nx][ny];
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && neighbors < 2) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            } else if (board[i][j] == 1 && neighbors > 3) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int iterations = 0;
    while (iterations < 100) {
        printBoard();
        nextGeneration();
        iterations++;
        usleep(100000);
    }
    return 0;
}