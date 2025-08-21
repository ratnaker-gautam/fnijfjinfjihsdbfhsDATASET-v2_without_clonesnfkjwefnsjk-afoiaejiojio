//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define N 9

// Function to print the Sudoku board
void printBoard(int board[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%2d ", board[r][d]);
        }
        printf("\n");
    }
}

// Check if a number is safe to place in the given row, column, and 3x3 box
int isSafe(int board[N][N], int row, int col, int num) {
    // Check if the number is not in the current row and column
    for (int x = 0; x < N; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return 0; // It's not safe
        }
    }

    // Check the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i + startRow][j + startCol] == num) {
                return 0; // It's not safe
            }
        }
    }
    return 1; // It's safe
}

// Solve the Sudoku using backtracking
int solveSudoku(int board[N][N]) {
    int row, col;
    int isEmpty = 1;

    // Find an empty cell
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) { // 0 represents an empty cell
                isEmpty = 0; // Found an empty cell
                break;
            }
        }
        if (!isEmpty)
            break;
    }

    // If there is no empty cell, the Sudoku is solved
    if (isEmpty) {
        return 1;
    }

    // Try digits from 1 to 9
    for (int num = 1; num <= N; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Place the digit

            // Recursively attempt to solve the rest of the board
            if (solveSudoku(board)) {
                return 1; // If solved, return true
            }

            // If placing num didn't lead to a solution, reset and try again
            board[row][col] = 0;
        }
    }
    return 0; // Trigger backtracking
}

// Main function to execute the Sudoku solver
int main() {
    int sudoku[N][N] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    printf("Sudoku Puzzle:\n");
    printBoard(sudoku);

    if (solveSudoku(sudoku)) {
        printf("\nSolved Sudoku:\n");
        printBoard(sudoku);
    } else {
        printf("\nNo solution exists.\n");
    }

    return 0;
}