//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: intelligent
#include <stdio.h>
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

// Check if current number is safe to place in the current cell
bool isSafe(int board[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false;
        }
    }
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

// Solve Sudoku using Backtracking
bool solveSudoku(int board[N][N]) {
    int row, col, empty = 0;
    bool isFound = false;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                isFound = true;
                break;
            }
        }
        if (isFound) {
            break;
        }
    }

    // No empty cell means puzzle solved
    if (!isFound) {
        return true;
    }

    for (int num = 1; num <= N; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(board)) {
                return true;
            }
            // Backtrack
            board[row][col] = 0;
        }
    }
    return false;
}

// Function to read the Sudoku board from input
void readBoard(int board[N][N]) {
    printf("Enter the Sudoku puzzle (use 0 for empty cells):\n");
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            scanf("%d", &board[r][d]);
        }
    }
}

// Main function
int main() {
    int board[N][N] = {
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

    printf("Original Sudoku Board:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("Solved Sudoku Board:\n");
        printBoard(board);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}