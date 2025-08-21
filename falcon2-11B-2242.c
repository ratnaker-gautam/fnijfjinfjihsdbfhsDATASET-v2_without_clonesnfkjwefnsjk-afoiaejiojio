//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 9
#define BOARD_SIZE 9
#define BOARD_SIZE_2 (BOARD_SIZE * BOARD_SIZE)
#define SUCCESS 1
#define FAILURE 0

// Function to check if a given number is valid to be placed in a cell
bool isValid(int board[BOARD_SIZE][BOARD_SIZE], int row, int col, int num) {
    // Check if the number is already present in the current row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i] == num) {
            return false;
        }
    }

    // Check if the number is already present in the current column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }

    // Check if the number is already present in the current 3x3 subgrid
    int row_offset = row - row % 3;
    int col_offset = col - col % 3;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[row_offset + i][col_offset + j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Function to solve the Sudoku board
int solveSudoku(int board[BOARD_SIZE][BOARD_SIZE]) {
    // Find an empty cell
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                // Try to place numbers from 1 to 9 in the empty cell
                for (int num = 1; num <= 9; num++) {
                    if (isValid(board, i, j, num)) {
                        board[i][j] = num;

                        // Recursively solve the subproblem
                        if (solveSudoku(board)) {
                            return SUCCESS;
                        }

                        // If the backtracking failed, backtrack and try another number
                        board[i][j] = 0;
                    }
                }

                // If no valid number was found, the current cell is unsolvable
                return FAILURE;
            }
        }
    }

    return SUCCESS;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE] = {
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

    int result = solveSudoku(board);

    if (result == SUCCESS) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku unsolvable!\n");
    }

    return 0;
}