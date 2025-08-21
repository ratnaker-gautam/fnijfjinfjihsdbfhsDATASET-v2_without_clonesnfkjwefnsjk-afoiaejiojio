//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Function to check if a number is valid in a specific row, column or box
int isValid(int board[][9], int row, int col, int value) {
    // Check if the value already exists in the row
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }

    // Check if the value already exists in the column
    for (int i = 0; i < 9; i++) {
        if (board[i][col] == value) {
            return 0;
        }
    }

    // Check if the value already exists in the 3x3 box
    int boxX = (row / 3) * 3;
    int boxY = (col / 3) * 3;
    for (int i = boxX; i < boxX + 3; i++) {
        for (int j = boxY; j < boxY + 3; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle
int solveSudoku(int board[][9]) {
    int row, col;

    // Iterate through each empty cell in the board
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (board[row][col] == 0) {
                for (int value = 1; value <= 9; value++) {
                    if (isValid(board, row, col, value)) {
                        board[row][col] = value;
                        if (solveSudoku(board)) {
                            return 1;
                        }

                        // If we reach here, backtracking is needed
                        board[row][col] = 0;
                    }
                }

                // If we reach here, no valid solution found
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    // Initial board state
    int board[9][9] = {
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

    // Solve the Sudoku puzzle
    if (solveSudoku(board)) {
        // Print the solved board
        printf("Solution: \n");
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}