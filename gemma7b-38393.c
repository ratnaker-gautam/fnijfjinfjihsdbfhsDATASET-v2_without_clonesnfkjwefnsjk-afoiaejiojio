//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX 9

int main() {
    int sudoku[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
                              {6, 0, 0, 1, 9, 5, 0, 0, 0},
                              {0, 9, 8, 0, 0, 0, 0, 0, 0},
                              {8, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 4},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int i, j, k, l, found = 0;

    // Loop through the Sudoku board
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            // Check if the cell is empty
            if (sudoku[i][j] == 0) {
                // Loop through the possible numbers for the cell
                for (k = 1; k <= MAX; k++) {
                    // Check if the number is valid
                    if (valid(sudoku, i, j, k)) {
                        // Place the number in the cell
                        sudoku[i][j] = k;

                        // Recursively solve the Sudoku
                        if (solveSudoku(sudoku) == 1) {
                            found = 1;
                        }

                        // Remove the number from the cell
                        sudoku[i][j] = 0;
                    }
                }
            }
        }
    }

    // Print the Sudoku board
    if (found) {
        for (i = 0; i < MAX; i++) {
            for (j = 0; j < MAX; j++) {
                printf("%d ", sudoku[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.");
    }

    return 0;
}

int valid(int sudoku[MAX][MAX], int i, int j, int k) {
    // Check if the number is valid for the row
    for (int l = 0; l < MAX; l++) {
        if (sudoku[i][l] == k) {
            return 0;
        }
    }

    // Check if the number is valid for the column
    for (int l = 0; l < MAX; l++) {
        if (sudoku[l][j] == k) {
            return 0;
        }
    }

    // Check if the number is valid for the 3x3 box
    int box_i = i / 3;
    int box_j = j / 3;
    for (int l = box_i * 3; l < box_i * 3 + 3; l++) {
        for (int m = box_j * 3; m < box_j * 3 + 3; m++) {
            if (sudoku[l][m] == k) {
                return 0;
            }
        }
    }

    return 1;
}

int solveSudoku(int sudoku[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            // If the cell is empty and the number is valid, place the number in the cell
            if (sudoku[i][j] == 0 && valid(sudoku, i, j, sudoku[i][j]) == 1) {
                sudoku[i][j] = 1;
                if (solveSudoku(sudoku) == 1) {
                    return 1;
                } else {
                    sudoku[i][j] = 0;
                }
            }
        }
    }

    return 0;
}