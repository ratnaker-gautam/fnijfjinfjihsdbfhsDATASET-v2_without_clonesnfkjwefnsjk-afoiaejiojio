//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define GENERATIONS 100

int board[HEIGHT][WIDTH];
int nextBoard[HEIGHT][WIDTH];

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < HEIGHT) && (y + j >= 0 && y + j < WIDTH)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1) {
                nextBoard[i][j] = 1;
                if (neighbors < 2) {
                    nextBoard[i][j] = 0;
                }
            } else {
                nextBoard[i][j] = 0;
                if (neighbors == 3) {
                    nextBoard[i][j] = 1;
                }
            }
        }
    }
}

void gameOfLife() {
    initBoard();
    for (int i = 0; i < GENERATIONS; i++) {
        printBoard();
        nextGeneration();
        for (int j = 0; j < HEIGHT; j++) {
            for (int k = 0; k < WIDTH; k++) {
                board[j][k] = nextBoard[j][k];
            }
        }
    }
}

int main() {
    srand(time(NULL));
    gameOfLife();
    return 0;
}