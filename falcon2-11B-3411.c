//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void solve_sudoku(int sudoku[][9], int board_size) {
    int row, col;
    int num, next_num;

    // Check if the board is empty
    if (board_size == 0) {
        return;
    }

    // Iterate through each cell
    for (row = 0; row < board_size; row++) {
        for (col = 0; col < board_size; col++) {
            if (sudoku[row][col] == 0) {
                // Find the next available number
                for (num = 1; num <= 9; num++) {
                    if (check_cell(sudoku, row, col, num)) {
                        // Store the number in the cell
                        sudoku[row][col] = num;

                        // Recursively solve the rest of the board
                        solve_sudoku(sudoku, board_size - 1);

                        // Backtrack if the solution is invalid
                        if (!check_board(sudoku, board_size)) {
                            sudoku[row][col] = 0;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    // Create the initial Sudoku board
    int sudoku[9][9] = {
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

    // Get the size of the board
    int board_size = 9;

    // Solve the Sudoku puzzle
    solve_sudoku(sudoku, board_size);

    // Print the solved Sudoku board
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }

    return 0;
}

// Helper function to check if a number is valid in a cell
int check_cell(int sudoku[][9], int row, int col, int num) {
    int i, j;

    // Check row
    for (i = 0; i < 9; i++) {
        if (sudoku[row][i] == num || sudoku[i][col] == num) {
            return 0;
        }
    }

    // Check column
    for (j = 0; j < 9; j++) {
        if (sudoku[j][col] == num) {
            return 0;
        }
    }

    // Check sub-grid
    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;
    for (i = start_row; i < start_row + 3; i++) {
        for (j = start_col; j < start_col + 3; j++) {
            if (sudoku[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Helper function to check if the Sudoku board is valid
int check_board(int sudoku[][9], int board_size) {
    int i, j;

    // Check rows
    for (i = 0; i < board_size; i++) {
        int num = 1;
        for (j = 0; j < board_size; j++) {
            if (sudoku[i][j]!= num) {
                return 0;
            }
            num++;
        }
    }

    // Check columns
    for (j = 0; j < board_size; j++) {
        int num = 1;
        for (i = 0; i < board_size; i++) {
            if (sudoku[i][j]!= num) {
                return 0;
            }
            num++;
        }
    }

    // Check sub-grids
    int start_row = 0;
    int start_col = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            int num = 1;
            for (int k = start_row; k < start_row + 3; k++) {
                for (int l = start_col; l < start_col + 3; l++) {
                    if (sudoku[k][l]!= num) {
                        return 0;
                    }
                    num++;
                }
            }
            start_row += 3;
            start_col += 3;
        }
    }

    return 1;
}