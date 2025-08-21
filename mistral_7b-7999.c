//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 9
#define GRID_SIZE (BOARD_SIZE * BOARD_SIZE)

// Function to check if a number can be placed at a given position in a grid
bool is_valid(int grid[BOARD_SIZE][BOARD_SIZE], int row, int col, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return false;
        }
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Function to print a Sudoku grid
void print_grid(int grid[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (j > 0) printf(" | ");
            if (grid[i][j] == 0) printf("__|");
            else printf("%d| ", grid[i][j]);
        }
        printf("\n---+---+---\n");
    }
}

// Function to solve a Sudoku puzzle using recursive backtracking
bool solve_sudoku(int grid[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    if (row >= BOARD_SIZE) return true; // All rows have been filled

    if (col == BOARD_SIZE) { // Reached the end of a row, move to the next one
        return solve_sudoku(grid, row + 1, 0);
    }

    if (grid[row][col] != 0) { // Current cell already has a value, move to the next one
        return solve_sudoku(grid, row, col + 1);
    }

    for (int num = 1; num <= BOARD_SIZE; num++) {
        if (is_valid(grid, row, col, num)) {
            grid[row][col] = num;
            if (solve_sudoku(grid, row, col + 1)) {
                return true;
            }
            // If backtracking fails, undo the current move and try the next number
            grid[row][col] = 0;
        }
    }

    return false;
}

int main() {
    srand(time(NULL));

    int grid[BOARD_SIZE][BOARD_SIZE] = {0};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (rand() % 2 == 0) { // Fill random cells with values
                grid[i][j] = rand() % (BOARD_SIZE + 1);
            }
        }
    }

    printf("The puzzle:\n");
    print_grid(grid);

    if (solve_sudoku(grid, 0, 0)) {
        printf("\nThe solution:\n");
        print_grid(grid);
    } else {
        printf("\nThis puzzle is unsolvable.\n");
    }

    return 0;
}