//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
void printBoard(int board[SIZE][SIZE]);
bool findEmpty(int board[SIZE][SIZE], int *row, int *col);
bool isValid(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
void initializeBoard(int board[SIZE][SIZE]);

// Function to print the board
void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to find an empty space in the Sudoku board
bool findEmpty(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true; // Found an empty space
            }
        }
    }
    return false; // No empty space found
}

// Function to check if placing num at (row, col) is valid
bool isValid(int board[SIZE][SIZE], int row, int col, int num) {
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

    // Check the 3x3 sub-grid
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    return true; // No conflicts found
}

// Function to solve the Sudoku board
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    // If no empty space is found, we are done
    if (!findEmpty(board, &row, &col)) {
        return true; // Solved
    }

    // Try numbers 1 to 9
    for (int num = 1; num <= SIZE; num++) {
        if (isValid(board, row, col, num)) {
            board[row][col] = num; // Make the move

            // Recursively attempt to solve the Sudoku
            if (solveSudoku(board)) {
                return true;
            }

            // Backtrack, undo the move
            board[row][col] = 0;
        }
    }
    return false; // Trigger backtracking
}

// Function to initialize the Sudoku board with a puzzle
void initializeBoard(int board[SIZE][SIZE]) {
    // Example Sudoku puzzle
    int boardData[SIZE][SIZE] = {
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

    // Copy the example data to the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = boardData[i][j];
        }
    }
}

// Main function to drive the Sudoku solver
int main() {
    int board[SIZE][SIZE];

    // Initialize the Sudoku board
    initializeBoard(board);
    
    printf("Original Sudoku Puzzle:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSolved Sudoku Puzzle:\n");
        printBoard(board);
    } else {
        printf("No solution exists for the given Sudoku puzzle.\n");
    }

    return 0;
}