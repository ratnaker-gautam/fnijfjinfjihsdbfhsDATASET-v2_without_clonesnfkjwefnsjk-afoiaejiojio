//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: complete
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define ROWS 9
#define COLS 9

// Represents a single cell in the Sudoku puzzle
struct cell {
    int value;
    bool solved;
};

// Represents the entire Sudoku puzzle
struct sudoku {
    struct cell cells[ROWS][COLS];
    bool solved;
};

// Checks if a given cell is valid for a given puzzle
bool is_valid_cell(struct sudoku* puzzle, int row, int col, int value) {
    // Check if the value is already in the row or column
    for (int i = 0; i < ROWS; i++) {
        if (puzzle->cells[i][col].value == value) {
            return false;
        }
    }
    for (int j = 0; j < COLS; j++) {
        if (puzzle->cells[row][j].value == value) {
            return false;
        }
    }

    // Check if the value is already in the 3x3 subgrid
    int row_offset = row / 3;
    int col_offset = col / 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (puzzle->cells[row_offset * 3 + i][col_offset * 3 + j].value == value) {
                return false;
            }
        }
    }

    return true;
}

// Solves a Sudoku puzzle
bool solve_sudoku(struct sudoku* puzzle) {
    // Check if the puzzle is already solved
    if (puzzle->solved) {
        return true;
    }

    // Find an unsolved cell
    int row = -1;
    int col = -1;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!puzzle->cells[i][j].solved) {
                row = i;
                col = j;
                break;
            }
        }
        if (row!= -1) {
            break;
        }
    }
    if (row == -1 && col == -1) {
        return true; // Puzzle is solved
    }

    // Try all possible values for the cell
    for (int i = 1; i <= 9; i++) {
        if (is_valid_cell(puzzle, row, col, i)) {
            // Set the value and mark the cell as solved
            puzzle->cells[row][col].value = i;
            puzzle->cells[row][col].solved = true;

            // Recursively solve the puzzle
            if (solve_sudoku(puzzle)) {
                return true;
            }

            // If the recursive call failed, backtrack
            puzzle->cells[row][col].value = 0;
            puzzle->cells[row][col].solved = false;
        }
    }

    return false;
}

// Prints the Sudoku puzzle
void print_sudoku(struct sudoku* puzzle) {
    printf("----- S U D O K U -----\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%3d | ", puzzle->cells[i][j].value);
        }
        printf("\n");
    }
    printf("----- S U D O K U -----\n");
}

// Main function
int main() {
    struct sudoku puzzle;

    // Initialize the puzzle with random values
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            puzzle.cells[i][j].value = rand() % 9 + 1;
            puzzle.cells[i][j].solved = false;
        }
    }

    // Solve the puzzle
    solve_sudoku(&puzzle);

    // Print the solved puzzle
    print_sudoku(&puzzle);

    return 0;
}