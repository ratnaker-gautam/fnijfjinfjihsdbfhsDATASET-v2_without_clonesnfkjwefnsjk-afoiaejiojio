//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

int board[HEIGHT][WIDTH];

void createBoard() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == x && j == y))
                continue;
            if (board[(y + i) / 2][(x + j) / 2] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration() {
    int newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                newBoard[i][j] = DEAD;
            } else if (board[i][j] == DEAD && neighbors == 3) {
                newBoard[i][j] = ALIVE;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    createBoard();
    int generation = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generation++;
        if (generation % 100 == 0) {
            printf("\nGeneration %d\n", generation);
        }
    }
    return 0;
}