//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 9
#define NUM_VALUES 9
#define TRUE 1
#define FALSE 0

int board[BOARD_SIZE][BOARD_SIZE];

bool is_valid_move(int row, int col, int value) {
    // Check if the value is already in the row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i] == value) {
            return FALSE;
        }
    }

    // Check if the value is already in the column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][col] == value) {
            return FALSE;
        }
    }

    // Check if the value is already in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board[i][j] == value) {
                return FALSE;
            }
        }
    }

    return TRUE;
}

bool solve_sudoku() {
    // Iterate over all the cells in the board
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            // If the cell is empty, try to fill it with a valid value
            if (board[row][col] == 0) {
                for (int value = 1; value <= NUM_VALUES; value++) {
                    if (is_valid_move(row, col, value)) {
                        board[row][col] = value;
                        // Recursively solve the rest of the board
                        if (solve_sudoku()) {
                            return TRUE;
                        } else {
                            // If the recursive call failed, reset the cell to 0
                            board[row][col] = 0;
                        }
                    }
                }
                // If no valid value was found, return false
                return FALSE;
            }
        }
    }

    // If all the cells have been filled with valid values, return true
    return TRUE;
}

int main() {
    // Initialize the board with the given values
    board[0][0] = 5;
    board[0][1] = 3;
    board[0][4] = 6;
    board[1][0] = 6;
    board[1][3] = 1;
    board[1][4] = 9;
    board[1][5] = 5;
    board[2][1] = 9;
    board[2][2] = 8;
    board[2][7] = 6;
    board[2][8] = 1;
    board[3][0] = 8;
    board[3][4] = 2;
    board[3][8] = 3;
    board[4][0] = 4;
    board[4][6] = 2;
    board[5][0] = 2;
    board[5][2] = 6;
    board[5][6] = 8;
    board[5][7] = 4;
    board[5][8] = 9;
    board[6][4] = 5;
    board[6][7] = 1;
    board[7][3] = 4;
    board[7][4] = 3;
    board[8][4] = 7;

    // Print the board before solving
    printf("Unsolved board:\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }

    // Solve the sudoku
    if (solve_sudoku()) {
        // Print the solved board
        printf("Solved board:\n");
        for (int row = 0; row < BOARD_SIZE; row++) {
            for (int col = 0; col < BOARD_SIZE; col++) {
                printf("%d ", board[row][col]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}