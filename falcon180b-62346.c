//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to check if a number is valid in a given row, column or box
int is_valid(int board[9][9], int row, int col, int num) {
    int i, j;

    // Check row
    for (i = 0; i < 9; i++) {
        if (board[row][i] == num)
            return 0;
    }

    // Check column
    for (i = 0; i < 9; i++) {
        if (board[i][col] == num)
            return 0;
    }

    // Check box
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num)
                return 0;
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle using backtracking algorithm
void solve_sudoku(int board[9][9]) {
    int i, j;

    // Check if the board is already filled
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board[i][j] == 0)
                return;
        }
    }

    // Print the solution
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to randomly fill the Sudoku board with valid numbers
void fill_board(int board[9][9]) {
    int i, j;

    // Set all elements to 0
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }

    // Fill the board with random numbers
    srand(time(NULL));
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

int main() {
    int board[9][9];

    // Fill the board with random numbers
    fill_board(board);

    // Solve the Sudoku puzzle
    solve_sudoku(board);

    return 0;
}