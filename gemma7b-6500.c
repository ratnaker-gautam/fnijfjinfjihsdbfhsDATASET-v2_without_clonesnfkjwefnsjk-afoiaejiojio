//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Define a Sudoku board
#define BOARD_SIZE 9
int sudoku_board[BOARD_SIZE][BOARD_SIZE] = {{
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 0, 0},
    {8, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 4},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
}};

// Function to solve Sudoku
void solve_sudoku() {
    int i, j, k;

    // Iterate over the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            // If the cell is empty, search for the solution
            if (sudoku_board[i][j] == 0) {
                for (k = 1; k <= 9; k++) {
                    // If the cell can be filled with the current number, and the number is not already used in the row, column, or 3x3 box, fill the cell
                    if (sudoku_board[i][j] == k && is_valid(i, j, k) && is_available(i, j, k)) {
                        sudoku_board[i][j] = k;
                        solve_sudoku();
                        sudoku_board[i][j] = 0;
                    }
                }
            }
        }
    }

    // If the solution is found, print the board
    print_sudoku();
}

// Function to print the Sudoku board
void print_sudoku() {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", sudoku_board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid for the given cell
int is_valid(int r, int c, int n) {
    int i, j;

    // Check if the number is valid for the row
    for (i = 0; i < BOARD_SIZE; i++) {
        if (sudoku_board[r][i] == n) {
            return 0;
        }
    }

    // Check if the number is valid for the column
    for (j = 0; j < BOARD_SIZE; j++) {
        if (sudoku_board[j][c] == n) {
            return 0;
        }
    }

    // Check if the number is valid for the 3x3 box
    int box_r = r / 3;
    int box_c = c / 3;
    for (i = box_r * 3; i < box_r * 3 + 3; i++) {
        for (j = box_c * 3; j < box_c * 3 + 3; j++) {
            if (sudoku_board[i][j] == n) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to check if a number is available for the given cell
int is_available(int r, int c, int n) {
    return sudoku_board[r][c] == 0;
}

int main() {
    solve_sudoku();

    return 0;
}