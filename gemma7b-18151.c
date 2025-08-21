//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define SUDO_SIZE 9

#define EMPTY 0
#define FILLED 1

int sudoku[SUDO_SIZE][SUDO_SIZE] = {{EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
                              {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY}};

void solveSudoku() {
    int i, j, k;

    for (i = 0; i < SUDO_SIZE; i++) {
        for (j = 0; j < SUDO_SIZE; j++) {
            if (sudoku[i][j] == EMPTY) {
                for (k = 0; k < SUDO_SIZE; k++) {
                    if (sudoku[k][j] == FILLED && i != k) {
                        sudoku[i][j] = FILLED;
                        solveSudoku();
                        sudoku[i][j] = EMPTY;
                    }
                }
            }
        }
    }

    if (sudoku[0][0] == FILLED && sudoku[0][1] == FILLED && sudoku[0][2] == FILLED
        && sudoku[1][0] == FILLED && sudoku[1][1] == FILLED && sudoku[1][2] == FILLED
        && sudoku[2][0] == FILLED && sudoku[2][1] == FILLED && sudoku[2][2] == FILLED) {
        printf("Solution:\n");
        for (i = 0; i < SUDO_SIZE; i++) {
            for (j = 0; j < SUDO_SIZE; j++) {
                printf("%d ", sudoku[i][j]);
            }
            printf("\n");
        }
    }
}

int main() {
    solveSudoku();

    return 0;
}