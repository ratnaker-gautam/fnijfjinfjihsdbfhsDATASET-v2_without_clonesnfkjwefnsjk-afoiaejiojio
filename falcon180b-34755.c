//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 30
#define NEIGHBORS 8

int board[ROWS][COLS];

void initBoard() {
    srand(time(NULL));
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
            int row = (x + i + ROWS) % ROWS;
            int col = (y + j + COLS) % COLS;
            if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
                count += board[row][col];
            }
        }
    }
    return count;
}

void nextGeneration() {
    int newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    initBoard();
    printf("Initial board:\n");
    printBoard();

    int iterations;
    printf("Enter number of iterations: ");
    scanf("%d", &iterations);

    for (int i = 0; i < iterations; i++) {
        nextGeneration();
        printf("Board after iteration %d:\n", i + 1);
        printBoard();
        usleep(100000); // Delay for animation effect
    }

    return 0;
}