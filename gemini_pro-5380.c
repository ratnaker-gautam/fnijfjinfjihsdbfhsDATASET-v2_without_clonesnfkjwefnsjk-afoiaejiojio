//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define BOARD_SIZE 9

// Create a 2D array to represent the Sudoku board
int board[BOARD_SIZE][BOARD_SIZE];

// Check if a number is valid in a given row
int is_valid_row(int row, int num) {
    for (int col = 0; col < BOARD_SIZE; col++) {
        if (board[row][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Check if a number is valid in a given column
int is_valid_col(int col, int num) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        if (board[row][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Check if a number is valid in a given 3x3 box
int is_valid_box(int row, int col, int num) {
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
        for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Check if a number is valid in a given cell
int is_valid_cell(int row, int col, int num) {
    return is_valid_row(row, num) && is_valid_col(col, num) && is_valid_box(row, col, num);
}

// Find an empty cell
int find_empty_cell(int *row, int *col) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;
}

// Solve the Sudoku puzzle
int solve_sudoku() {
    int row, col;
    if (!find_empty_cell(&row, &col)) {
        return 1;
    }

    for (int num = 1; num <= BOARD_SIZE; num++) {
        if (is_valid_cell(row, col, num)) {
            board[row][col] = num;

            if (solve_sudoku()) {
                return 1;
            } else {
                board[row][col] = 0;
            }
        }
    }

    return 0;
}

// Print the Sudoku solution
void print_solution() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Read the Sudoku puzzle from the user
    printf("Enter the Sudoku puzzle:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            scanf("%d ", &board[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    if (solve_sudoku()) {
        printf("The solution to the Sudoku puzzle is:\n");
        print_solution();
    } else {
        printf("No solution found.\n");
    }

    return 0;
}