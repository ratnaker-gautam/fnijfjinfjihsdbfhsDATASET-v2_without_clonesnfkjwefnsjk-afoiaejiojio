//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

// Function to check if a number is valid in a given row, column or box
int isValid(int board[SIZE][SIZE], int num, int row, int col) {
    // Check row
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    // Calculate box coordinates
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;

    // Check box
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to solve the Sudoku puzzle using backtracking algorithm
void solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    // Fill the board with random numbers
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }

    // Solve the puzzle
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == 0) {
                // Try numbers from 1 to 9
                for (int num = 1; num <= 9; num++) {
                    if (isValid(board, num, row, col)) {
                        board[row][col] = num;

                        // Check if the board is complete
                        if (row == SIZE - 1 && col == SIZE - 1) {
                            printBoard(board);
                            return;
                        }

                        // Move to the next empty cell
                        solveSudoku(board);

                        if (row == SIZE - 1 && col == SIZE - 1) {
                            printBoard(board);
                            return;
                        }

                        // Backtrack if no valid number is found
                        board[row][col] = 0;
                    }
                }
            }
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    solveSudoku(board);
    return 0;
}