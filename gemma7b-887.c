//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 9

typedef struct Cell {
    int value;
    int row;
    int col;
    int box;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE] = {{
    {5, 3, 0, 0},
    {6, 0, 0, 0},
    {0, 9, 8, 0},
    {0, 0, 0, 0},
    {8, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0}
}};

void solveSudoku(void) {
    int i, j, k;
    Cell *cell;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            cell = &cells[i][j];
            if (cell->value == 0) {
                for (k = 0; k < BOARD_SIZE; k++) {
                    if (cell->row != k && cell->col != k && cells[k][j].value == 0) {
                        cell->value = k + 1;
                        solveSudoku();
                        cell->value = 0;
                    }
                }
            }
        }
    }

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", cells[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    solveSudoku();

    return 0;
}