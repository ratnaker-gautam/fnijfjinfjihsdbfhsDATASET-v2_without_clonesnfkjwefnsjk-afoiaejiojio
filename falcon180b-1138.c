//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 20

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

void countNeighbors(int x, int y, int count[3][3]) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + SIZE) % SIZE;
            int ny = (y + j + SIZE) % SIZE;
            if (i == 0 && j == 0)
                continue;
            count[i + 1][j + 1] = board[nx][ny];
        }
    }
}

void nextGeneration() {
    int count[3][3];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int liveNeighbors = 0;
            countNeighbors(i, j, count);
            for (int k = 0; k < 3; k++) {
                for (int l = 0; l < 3; l++) {
                    liveNeighbors += count[k][l];
                }
            }
            if (board[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3))
                board[i][j] = 0;
            else if (board[i][j] == 0 && liveNeighbors == 3)
                board[i][j] = 1;
        }
    }
}

int main() {
    srand(time(0));
    initBoard();
    int generation = 0;
    while (true) {
        system("clear");
        printf("Generation %d\n", generation);
        printBoard();
        nextGeneration();
        generation++;
        usleep(100000);
    }
    return 0;
}