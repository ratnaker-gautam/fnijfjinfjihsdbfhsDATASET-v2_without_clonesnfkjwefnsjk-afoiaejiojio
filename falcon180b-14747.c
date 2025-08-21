//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 80
#define POPULATION 100
#define NEIGHBOURS 8
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = DEAD;
        }
    }
}

void randomizeBoard() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < POPULATION; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        board[x][y] = ALIVE;
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbours(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                if (board[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbours = countNeighbours(i, j);
            if (board[i][j] == ALIVE) {
                if (neighbours < 2 || neighbours > 3) {
                    board[i][j] = DEAD;
                }
            } else {
                if (neighbours == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    initBoard();
    randomizeBoard();
    int generation = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generation++;
        if (generation == 100) {
            break;
        }
        usleep(100000);
    }
    return 0;
}