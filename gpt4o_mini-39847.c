//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: high level of detail
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col);
bool isValid(int board[SIZE][SIZE]);

// Main function
int main() {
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

    printf("Sudoku Puzzle:\n");
    printBoard(board);
    
    if (solveSudoku(board))
        printf("Solved Sudoku:\n");
    else
        printf("No solution exists.\n");

    printBoard(board);
    return 0;
}

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }
}

// Function to check if it's safe to place a number in the given cell
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Check the row
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num) {
            return false;
        }
    }

    // Check the column
    for (int x = 0; x < SIZE; x++) {
        if (board[x][col] == num) {
            return false;
        }
    }

    // Check the 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    
    return true; // Safe to place the number
}

// Function to solve the Sudoku puzzle using backtracking
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    // If there's no empty cell, we're done
    if (!findEmptyLocation(board, &row, &col)) {
        return true;
    }

    // Try digits 1-9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Make the tentative assignment

            // Return if we can continue solving
            if (solveSudoku(board)) {
                return true;
            }

            // If not, reset and try the next number
            board[row][col] = 0;
        }
    }
    return false; // Trigger backtracking
}

// Function to find an empty location (0) on the Sudoku board
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true; // Return the location of the empty cell
            }
        }
    }
    return false; // No empty cell found
}

// Function to check if the Sudoku board is valid (Not used in this implementation)
bool isValid(int board[SIZE][SIZE]) {
    // Here you could implement any additional validation logic if needed
    return true;
}