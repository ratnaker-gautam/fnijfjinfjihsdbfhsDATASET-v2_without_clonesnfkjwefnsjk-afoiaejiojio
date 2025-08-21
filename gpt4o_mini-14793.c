//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: inquisitive
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function prototype declarations
void printBoard(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
bool findEmptyLocation(int board[SIZE][SIZE], int* row, int* col);

int main() {
    // Initiating an example Sudoku puzzle, where 0 represents empty cells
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

    printf("Original Sudoku puzzle:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSolved Sudoku puzzle:\n");
        printBoard(board);
    } else {
        printf("\nNo solution exists for the provided Sudoku puzzle.\n");
    }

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

// Function to check if it's possible to place number 'num' at board[row][col]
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

    return true;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyLocation(board, &row, &col)) {
        return true; // Puzzle solved
    }

    // Attempt digits from 1 to 9
    for (int num = 1; num <= 9; num++) {
        // Check if placing num is safe
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Place the number

            // Recursively try to solve the rest of the board
            if (solveSudoku(board)) {
                return true; // Solution found
            }

            // Backtrack if placing num didn't lead to a solution
            board[row][col] = 0; // Undo placement
        }
    }
    return false; // Trigger backtracking
}

// Function to find an empty location on the Sudoku board
bool findEmptyLocation(int board[SIZE][SIZE], int* row, int* col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true; // Found an empty cell
            }
        }
    }
    return false; // No empty cells found
}