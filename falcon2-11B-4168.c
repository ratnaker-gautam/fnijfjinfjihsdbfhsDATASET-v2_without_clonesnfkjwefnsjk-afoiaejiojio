//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 9
#define BOARD_SIZE 9

// Function to print the Sudoku board
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    printf("+-------+-------+-------+\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("| ");
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("|\n");
        printf("+-------+-------+-------+\n");
    }
}

// Function to check if a cell is valid
int isValid(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int num) {
    // Check row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i] == num && i!= col) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][col] == num && i!= row) {
            return 0;
        }
    }

    // Check box
    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[box_row + i][box_col + j] == num && (i!= 0 || j!= 0)) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle
void solveSudoku(int board[BOARD_SIZE][BOARD_SIZE]) {
    // Check if the puzzle is already solved
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                return;
            }
        }
    }

    // Try all possible values for each empty cell
    int row, col;
    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isValid(board, row, col, num)) {
                        board[row][col] = num;

                        // Recursively solve the puzzle
                        solveSudoku(board);

                        // Backtrack if the puzzle is unsolvable
                        if (isValid(board, row, col, num)) {
                            board[row][col] = 0;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];

    // Generate a random Sudoku puzzle
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 10 + 1;
        }
    }

    // Print the initial Sudoku puzzle
    printf("Initial puzzle:\n");
    printBoard(board);

    // Solve the puzzle
    solveSudoku(board);

    // Print the solved Sudoku puzzle
    printf("\nSolved puzzle:\n");
    printBoard(board);

    return 0;
}