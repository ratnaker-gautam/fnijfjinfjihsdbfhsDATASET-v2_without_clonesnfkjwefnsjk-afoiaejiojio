//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <assert.h>

#define SUDOKU_SIZE 9

typedef struct {
    int value;
    bool possible_values[SUDOKU_SIZE];
} cell_t;

typedef struct {
    cell_t cells[SUDOKU_SIZE * SUDOKU_SIZE];
} sudoku_t;

static void print_sudoku(const sudoku_t *sudoku) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            printf("%d ", sudoku->cells[i * SUDOKU_SIZE + j].value);
        }
        printf("\n");
    }
}

static bool solve_sudoku(sudoku_t *sudoku) {
    // Find the first empty cell
    int i, j;
    for (i = 0; i < SUDOKU_SIZE; i++) {
        for (j = 0; j < SUDOKU_SIZE; j++) {
            if (sudoku->cells[i * SUDOKU_SIZE + j].value == 0) {
                goto found_empty_cell;
            }
        }
    }
    return true; // No empty cells, sudoku is solved

found_empty_cell:
    // Try all possible values for the empty cell
    for (int value = 1; value <= SUDOKU_SIZE; value++) {
        // Check if the value is possible
        if (!sudoku->cells[i * SUDOKU_SIZE + j].possible_values[value - 1]) {
            continue;
        }

        // Set the value and try to solve the rest of the sudoku
        sudoku->cells[i * SUDOKU_SIZE + j].value = value;
        if (solve_sudoku(sudoku)) {
            return true;
        } else {
            // The value did not lead to a solution, reset the cell
            sudoku->cells[i * SUDOKU_SIZE + j].value = 0;
        }
    }

    // No possible values for the empty cell, the sudoku is not solvable
    return false;
}

int main(void) {
    // Create a sudoku puzzle
    sudoku_t sudoku = {
        .cells = {
            { .value = 5, .possible_values = { true, false, false, false, false, false, false, false, false } },
            { .value = 3, .possible_values = { false, true, false, false, false, false, false, false, false } },
            { .value = 0, .possible_values = { false, false, true, true, true, true, true, true, true } },
            { .value = 6, .possible_values = { false, false, false, true, false, false, false, false, false } },
            { .value = 0, .possible_values = { false, false, false, false, true, true, true, true, true } },
            { .value = 0, .possible_values = { false, false, false, false, false, true, true, true, true } },
            { .value = 0, .possible_values = { false, false, true, true, true, true, true, true, true } },
            { .value = 9, .possible_values = { false, false, false, false, false, false, false, true, false } },
            { .value = 8, .possible_values = { false, false, false, false, false, false, false, false, true } }
        }
    };

    // Solve the sudoku
    if (solve_sudoku(&sudoku)) {
        // Print the solved sudoku
        print_sudoku(&sudoku);
    } else {
        printf("The sudoku is not solvable.\n");
    }

    return 0;
}