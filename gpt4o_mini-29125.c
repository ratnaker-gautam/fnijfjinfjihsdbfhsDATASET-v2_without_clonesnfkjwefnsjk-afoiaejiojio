//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: modular
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function Declarations
void printBoard(int board[SIZE][SIZE]);
bool isNumInRow(int board[SIZE][SIZE], int row, int num);
bool isNumInCol(int board[SIZE][SIZE], int col, int num);
bool isNumInBox(int board[SIZE][SIZE], int startRow, int startCol, int num);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col);

// Print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", board[r][d]);
        }
        printf("\n");
    }
}

// Check if a number is in the specified row
bool isNumInRow(int board[SIZE][SIZE], int row, int num) {
    for (int col = 0; col < SIZE; col++) {
        if (board[row][col] == num) {
            return true;
        }
    }
    return false;
}

// Check if a number is in the specified column
bool isNumInCol(int board[SIZE][SIZE], int col, int num) {
    for (int row = 0; row < SIZE; row++) {
        if (board[row][col] == num) {
            return true;
        }
    }
    return false;
}

// Check if a number is in the specified 3x3 box
bool isNumInBox(int board[SIZE][SIZE], int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row + startRow][col + startCol] == num) {
                return true;
            }
        }
    }
    return false;
}

// Check if it's safe to place a number in a cell
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    return !isNumInRow(board, row, num) &&
           !isNumInCol(board, col, num) &&
           !isNumInBox(board, row - row % 3, col - col % 3, num);
}

// Find an empty location on the board
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Solve the Sudoku puzzle using backtracking
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyLocation(board, &row, &col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(board)) {
                return true;
            }
            board[row][col] = 0; // Backtrack
        }
    }
    return false; // Trigger backtracking
}

// Example Sudoku puzzle
void initiatePuzzle(int board[SIZE][SIZE]) {
    int sample[SIZE][SIZE] = {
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
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = sample[i][j];
        }
    }
}

// Main function
int main() {
    int board[SIZE][SIZE];
    initiatePuzzle(board);
    printf("Sudoku puzzle:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSolved Sudoku:\n");
        printBoard(board);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}