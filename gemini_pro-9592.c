//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

int grid[SIZE][SIZE];

int is_valid(int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return 0;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;

    for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
        for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku() {
    int row, col;

    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= SIZE; num++) {
                    if (is_valid(row, col, num)) {
                        grid[row][col] = num;

                        if (solve_sudoku()) {
                            return 1;
                        } else {
                            grid[row][col] = 0;
                        }
                    }
                }

                return 0;
            }
        }
    }

    return 1;
}

int main() {
    // Initialize the grid with some values
    grid[0][0] = 5;
    grid[0][1] = 3;
    grid[0][4] = 7;
    grid[1][0] = 6;
    grid[1][3] = 1;
    grid[1][4] = 9;
    grid[1][5] = 5;
    grid[2][1] = 9;
    grid[2][2] = 8;
    grid[2][7] = 1;
    grid[3][0] = 1;
    grid[3][2] = 3;
    grid[3][6] = 8;
    grid[4][3] = 4;
    grid[4][5] = 6;
    grid[4][8] = 5;
    grid[5][4] = 2;
    grid[5][8] = 3;
    grid[6][7] = 9;
    grid[7][2] = 2;
    grid[7][6] = 6;
    grid[7][7] = 7;
    grid[8][3] = 8;
    grid[8][4] = 5;
    grid[8][8] = 1;

    // Print the initial grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Solve the Sudoku puzzle
    if (solve_sudoku()) {
        // Print the solved grid
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}