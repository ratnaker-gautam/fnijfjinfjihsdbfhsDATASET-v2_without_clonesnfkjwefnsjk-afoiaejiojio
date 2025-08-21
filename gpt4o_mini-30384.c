//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function declarations
void printBoard(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col);

// Main function
int main() {
    // Initial board configuration (0 indicates empty cell)
    int board[SIZE][SIZE] = {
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

    printf("Sudoku Board before solving:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSudoku Board after solving:\n");
        printBoard(board);
    } else {
        printf("No solution exists for the given Sudoku puzzle.\n");
    }

    return 0;
}

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", board[r][d]);
        }
        printf("\n");
    }
}

// Function to check if a number can be placed in a given cell
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Check row and column
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num || board[x][col] == num)
            return false;
    }

    // Check the 3x3 sub-box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r + startRow][c + startCol] == num)
                return false;
        }
    }
    return true;
}

// Function for solving the Sudoku puzzle using backtracking
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    // Check if there are any empty locations
    if (!findEmptyLocation(board, &row, &col))
        return true; // Puzzle solved

    // Try numbers 1 through 9 in the empty location
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Place the number

            // Recursively attempt to solve the remaining fields
            if (solveSudoku(board))
                return true; // Successfully solved

            // Undo the move (backtrack)
            board[row][col] = 0;
        }
    }
    return false; // Trigger backtracking
}

// Function to find an empty location on the board
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0)
                return true; // Found an empty location
        }
    }
    return false; // No empty location
}