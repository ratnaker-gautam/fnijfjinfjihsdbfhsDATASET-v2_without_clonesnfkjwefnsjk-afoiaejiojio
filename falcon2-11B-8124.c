//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A Sudoku puzzle is represented as a 2D array of 9x9 cells,
// where each cell can contain a number from 1 to 9.
// A cell that has been filled is represented as 1-9,
// while an empty cell is represented as 0.

// A Sudoku solution is represented as a 2D array of 9x9 cells,
// where each cell contains a number from 1 to 9,
// and all rows, columns, and 3x3 sub-grids have unique numbers.

// Function to check if a solution is valid
bool isValid(int puzzle[9][9], int row, int col, int num) {
    int r, c;
    for (r = 0; r < 9; r++) {
        for (c = 0; c < 9; c++) {
            if (puzzle[r][c] == num && r!= row && c!= col) {
                return false;
            }
        }
    }

    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            int startRow = 3 * (r + 1);
            int startCol = 3 * (c + 1);
            for (int i = startRow; i < startRow + 3; i++) {
                for (int j = startCol; j < startCol + 3; j++) {
                    if (puzzle[i][j] == num && i!= row && j!= col) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// Function to solve a Sudoku puzzle
bool solveSudoku(int puzzle[9][9]) {
    bool solved = false;
    int r, c;
    for (r = 0; r < 9; r++) {
        for (c = 0; c < 9; c++) {
            if (puzzle[r][c] == 0) {
                for (int i = 1; i <= 9; i++) {
                    if (isValid(puzzle, r, c, i)) {
                        puzzle[r][c] = i;
                        if (solveSudoku(puzzle)) {
                            solved = true;
                            break;
                        }
                        puzzle[r][c] = 0;
                    }
                }
                if (!solved) {
                    break;
                }
            }
        }
        if (solved) {
            break;
        }
    }
    return solved;
}

// Function to print a Sudoku puzzle
void printSudoku(int puzzle[9][9]) {
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            printf("%d ", puzzle[r][c]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int puzzle[9][9] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    if (solveSudoku(puzzle)) {
        printf("Sudoku solved!\n");
        printSudoku(puzzle);
    } else {
        printf("No solution found\n");
    }

    return 0;
}