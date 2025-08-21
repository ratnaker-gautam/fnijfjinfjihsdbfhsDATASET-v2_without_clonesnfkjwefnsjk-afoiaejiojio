//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    // Seed the random number generator
    srand(time(NULL));

    // Create a Sudoku puzzle
    int sudoku[9][9] = {{0, 0, 0, 0, 2, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 6, 0, 0},
                           {0, 0, 0, 0, 0, 8, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 1, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Solve the Sudoku puzzle
    solveSudoku(sudoku);

    // Print the solved Sudoku puzzle
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void solveSudoku(int sudoku[9][9]) {

    // Iterate over the Sudoku grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            // If the cell is empty
            if (sudoku[i][j] == 0) {
                // Iterate over the possible values for the cell
                for (int k = 1; k <= 9; k++) {
                    // If the value is not already used in the row
                    if (isUsedInRow(sudoku, i, k) == 0) {
                        // If the value is not already used in the column
                        if (isUsedInColumn(sudoku, j, k) == 0) {
                            // If the value is not already used in the 3x3 box
                            if (isUsedInBox(sudoku, i, j, k) == 0) {
                                // Try the value
                                sudoku[i][j] = k;

                                // Recursively solve the Sudoku puzzle
                                solveSudoku(sudoku);

                                // If the puzzle is solved, print it
                                if (isSolved(sudoku) == 1) {
                                    return;
                                }

                                // If the puzzle is not solved, reset the cell to 0
                                sudoku[i][j] = 0;
                            }
                        }
                    }
                }
            }
        }
    }

    // If the puzzle is not solved, return
    return;
}

int isUsedInRow(int sudoku[9][9], int i, int k) {
    for (int j = 0; j < 9; j++) {
        if (sudoku[i][j] == k) {
            return 1;
        }
    }

    return 0;
}

int isUsedInColumn(int sudoku[9][9], int j, int k) {
    for (int i = 0; i < 9; i++) {
        if (sudoku[i][j] == k) {
            return 1;
        }
    }

    return 0;
}

int isUsedInBox(int sudoku[9][9], int i, int j, int k) {
    int boxI = i / 3;
    int boxJ = j / 3;

    for (int x = boxI * 3; x < boxI * 3 + 3; x++) {
        for (int y = boxJ * 3; y < boxJ * 3 + 3; y++) {
            if (sudoku[x][y] == k) {
                return 1;
            }
        }
    }

    return 0;
}

int isSolved(int sudoku[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0) {
                return 0;
            }
        }
    }

    return 1;
}