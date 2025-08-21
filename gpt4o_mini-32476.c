//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 9

// Function to print the Sudoku board
void printBoard(int board[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", board[r][d]);
        }
        printf("\n");
    }
}

// Function to check if a number can be placed in a given position
bool isSafe(int board[N][N], int row, int col, int num) {
    // Check the row and column
    for (int x = 0; x < N; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false;
        }
    }
    
    // Check the sub-grid
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (board[r + startRow][d + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int board[N][N]) {
    int row, col;
    bool empty = true;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                empty = false;
                break;
            }
        }
        if (!empty) break;
    }

    if (empty) return true; // Puzzle solved

    for (int num = 1; num <= N; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(board)) { // Recursive call
                return true;
            }
            board[row][col] = 0; // Backtrack
        }
    }
    return false;
}

// Function to fill the Sudoku with a sample problem (0s are empty cells)
void fillSampleSudoku(int board[N][N]) {
    int sample[N][N] = {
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
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = sample[i][j];
}

int main() {
    int board[N][N] = {0};
    fillSampleSudoku(board); // Load sample Sudoku
    
    printf("Sudoku Board Before Solving:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSudoku Board After Solving:\n");
        printBoard(board);
    } else {
        printf("\nNo Solution Exists!\n");
    }

    return 0;
}