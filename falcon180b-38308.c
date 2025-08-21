//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define NEIGHBORS 8
#define MAX_AGE 3

typedef struct {
    int row;
    int col;
    int age;
} Cell;

void initBoard(Cell board[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
            board[i][j].age = rand() % MAX_AGE;
        }
    }
}

void printBoard(Cell board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j].age);
        }
        printf("\n");
    }
}

int countNeighbors(Cell board[ROWS][COLS], int row, int col) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) &&
                (row + i >= 0 && row + i < ROWS) &&
                (col + j >= 0 && col + j < COLS)) {
                count += board[row + i][col + j].age;
            }
        }
    }
    return count;
}

void nextGeneration(Cell board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (neighbors == 2 || neighbors == 3) {
                board[i][j].age++;
            } else if (neighbors < 2 || neighbors > 3) {
                board[i][j].age = 0;
            }
        }
    }
}

int main() {
    Cell board[ROWS][COLS];
    initBoard(board);
    int gen = 0;
    while (gen < 100) {
        printf("Generation %d:\n", gen);
        printBoard(board);
        nextGeneration(board);
        gen++;
        printf("\n");
    }
    return 0;
}