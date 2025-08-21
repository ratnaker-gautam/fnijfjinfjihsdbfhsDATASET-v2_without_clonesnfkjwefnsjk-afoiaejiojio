//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define SUDO_SIZE 9
#define SUDO_MAX 9

int main() {
    int sudoku[SUDO_SIZE][SUDO_SIZE] = {{0, 0, 0, 5, 0, 0, 0, 0, 0},
                                {6, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 9, 0, 0, 0, 0, 0, 0, 0},
                                {8, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 2, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 3, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 4},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int solveSudoku(int **sudoku) {
        for (int i = 0; i < SUDO_SIZE; i++) {
            for (int j = 0; j < SUDO_SIZE; j++) {
                if (sudoku[i][j] == 0) {
                    for (int k = 0; k < SUDO_MAX; k++) {
                        if (sudoku[i][k] == k && sudoku[k][j] == k) {
                            sudoku[i][j] = k;
                            if (solveSudoku(sudoku) == 1) {
                                return 1;
                            } else {
                                sudoku[i][j] = 0;
                            }
                        }
                    }
                    return 0;
                }
            }
        }

        return 1;
    }

    if (solveSudoku(sudoku) == 1) {
        printf("Solution:\n");
        for (int i = 0; i < SUDO_SIZE; i++) {
            for (int j = 0; j < SUDO_SIZE; j++) {
                printf("%d ", sudoku[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}