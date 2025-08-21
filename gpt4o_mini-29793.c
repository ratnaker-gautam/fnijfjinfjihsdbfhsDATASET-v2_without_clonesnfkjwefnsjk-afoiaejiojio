//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: protected
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
void printBoard(int board[SIZE][SIZE]);
bool findEmptyCell(int board[SIZE][SIZE], int *row, int *col);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to find an empty cell in the board
bool findEmptyCell(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true; // Found an empty cell
            }
        }
    }
    return false; // No empty cells
}

// Function to check if it is safe to place a num at board[row][col]
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num || board[x][col] == num || 
            board[row - row % 3 + x / 3][col - col % 3 + x % 3] == num) {
            return false; // num is already in the row, column or the 3x3 grid
        }
    }
    return true;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyCell(board, &row, &col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Place num

            if (solveSudoku(board)) { // Continue solving
                return true;
            }

            board[row][col] = 0; // Reset on backtrack
        }
    }
    return false; // Trigger backtracking
}

// Main function to execute the Sudoku solver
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

    printf("Original Sudoku Board:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSolved Sudoku Board:\n");
        printBoard(board);
    } else {
        printf("No solution exists!\n");
    }

    return 0;
}