//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helper function to check if a value is valid for a given row, column, or square
int isValid(int row, int col, int board[9][9], int boardSize) {
    // Check row
    for (int i = 0; i < boardSize; i++) {
        if (board[row][i] == board[col][i]) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < boardSize; i++) {
        if (board[i][col] == board[row][i]) {
            return 0;
        }
    }

    // Check square
    int squareX = (row / 3) * 3;
    int squareY = (col / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[squareX + i][squareY + j] == board[row][col]) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle using recursive backtracking
void solveSudoku(int board[9][9]) {
    int row, col;

    // Base case: the board is solved
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (board[row][col] == 0) {
                break;
            }
        }

        if (row == 9) {
            break;
        }
    }

    if (row == 9) {
        return;
    }

    // Get the current position
    row = row - 1;
    col = col - 1;

    // Check if the value is valid
    for (int i = 1; i <= 9; i++) {
        if (isValid(row, col, board, 9) && (board[row][col]!= i)) {
            board[row][col] = i;

            solveSudoku(board);

            // If we are here, the value is not valid or we have solved the puzzle
            board[row][col] = 0;
        }
    }
}

// Main function
int main() {
    int board[9][9] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0 } };

    solveSudoku(board);

    // Print the solved board
    printf("Solved Sudoku Board:\n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}