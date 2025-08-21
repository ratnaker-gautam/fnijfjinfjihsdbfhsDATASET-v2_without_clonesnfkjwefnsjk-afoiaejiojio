//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>

void printSudoku(int sudoku[][9], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

void setSudoku(int sudoku[][9], int rows, int cols, int value) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == 0 || i == (rows - 1) || j == 0 || j == (cols - 1)) {
                if (sudoku[i][j] == 0) {
                    sudoku[i][j] = value;
                }
            } else if (sudoku[i][j] == 0) {
                sudoku[i][j] = value;
                int row, col, value2;
                row = i / 3 * 3;
                col = j / 3 * 3;
                for (int k = 0; k < 3; k++) {
                    for (int l = 0; l < 3; l++) {
                        if (sudoku[row + k][col + l] == value) {
                            value2 = value;
                        }
                    }
                }
                if (value2!= value) {
                    sudoku[i][j] = 0;
                }
            }
        }
    }
}

void solveSudoku(int sudoku[][9], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (sudoku[i][j] == 0) {
                int value = 1;
                for (int k = 0; k < rows; k++) {
                    for (int l = 0; l < cols; l++) {
                        if (sudoku[k][l] == value) {
                            value = 0;
                            break;
                        }
                    }
                }
                if (value!= 0) {
                    setSudoku(sudoku, rows, cols, value);
                    solveSudoku(sudoku, rows, cols);
                }
            }
        }
    }
}

int main() {
    int sudoku[9][9] = {
        {8, 3, 0, 0, 7, 2, 0, 0, 6},
        {5, 0, 0, 1, 9, 0, 0, 0, 0},
        {6, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 3, 0},
        {0, 0, 0, 0, 8, 7, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 0, 6, 0, 0, 0, 0, 5},
        {0, 0, 0, 0, 1, 0, 9, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    int rows = 9, cols = 9;

    printf("Before solving: \n");
    printSudoku(sudoku, rows, cols);
    solveSudoku(sudoku, rows, cols);

    printf("\nAfter solving: \n");
    printSudoku(sudoku, rows, cols);

    return 0;
}