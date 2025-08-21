//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            if (i == 0 && j == 0)
                continue;
            count += board[nx][ny];
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && neighbors == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < 100; i++) {
        printBoard();
        nextGeneration();
    }
    return 0;
}