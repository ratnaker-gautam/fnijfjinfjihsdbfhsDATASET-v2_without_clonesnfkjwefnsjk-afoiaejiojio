//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 9

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int solved;
} Sudoku;

Sudoku* create_sudoku(void) {
    Sudoku* sudoku = malloc(sizeof(Sudoku));
    if (sudoku == NULL) {
        return NULL;
    }
    memset(sudoku, 0, sizeof(Sudoku));
    return sudoku;
}

void destroy_sudoku(Sudoku* sudoku) {
    free(sudoku);
}

int is_valid_move(Sudoku* sudoku, int row, int col, int value) {
    // Check row
    for (int i = 0; i < GRID_SIZE; i++) {
        if (sudoku->grid[row][i] == value) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < GRID_SIZE; i++) {
        if (sudoku->grid[i][col] == value) {
            return 0;
        }
    }

    // Check box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (sudoku->grid[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(Sudoku* sudoku) {
    // Find an empty cell
    int row, col;
    for (row = 0; row < GRID_SIZE; row++) {
        for (col = 0; col < GRID_SIZE; col++) {
            if (sudoku->grid[row][col] == 0) {
                goto found_empty_cell;
            }
        }
    }
    return 1; // No empty cells, sudoku is solved

found_empty_cell:

    // Try all possible values for the empty cell
    for (int value = 1; value <= GRID_SIZE; value++) {
        if (is_valid_move(sudoku, row, col, value)) {
            sudoku->grid[row][col] = value;

            // Recursively solve the sudoku
            if (solve_sudoku(sudoku)) {
                return 1; // Sudoku solved
            }

            // Backtrack if the sudoku is not solved
            sudoku->grid[row][col] = 0;
        }
    }

    return 0; // No solution found
}

void print_sudoku(Sudoku* sudoku) {
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            printf("%d ", sudoku->grid[row][col]);
        }
        printf("\n");
    }
}

int main(void) {
    Sudoku* sudoku = create_sudoku();
    if (sudoku == NULL) {
        fprintf(stderr, "Error: could not create sudoku\n");
        return 1;
    }

    // Initialize the sudoku grid
    sudoku->grid[0][0] = 5;
    sudoku->grid[0][1] = 3;
    sudoku->grid[0][4] = 6;
    sudoku->grid[1][0] = 6;
    sudoku->grid[1][3] = 1;
    sudoku->grid[1][4] = 9;
    sudoku->grid[1][5] = 5;
    sudoku->grid[2][1] = 9;
    sudoku->grid[2][2] = 8;
    sudoku->grid[2][7] = 1;
    sudoku->grid[3][0] = 1;
    sudoku->grid[3][2] = 6;
    sudoku->grid[3][6] = 2;
    sudoku->grid[3][7] = 8;
    sudoku->grid[4][3] = 4;
    sudoku->grid[4][5] = 7;
    sudoku->grid[4][8] = 3;
    sudoku->grid[5][0] = 3;
    sudoku->grid[5][4] = 8;
    sudoku->grid[5][6] = 1;
    sudoku->grid[6][0] = 8;
    sudoku->grid[6][3] = 5;
    sudoku->grid[6][8] = 1;
    sudoku->grid[7][2] = 2;
    sudoku->grid[7][6] = 6;
    sudoku->grid[8][1] = 6;
    sudoku->grid[8][7] = 2;

    // Solve the sudoku
    if (solve_sudoku(sudoku)) {
        printf("Sudoku solved:\n");
        print_sudoku(sudoku);
    } else {
        printf("No solution found\n");
    }

    destroy_sudoku(sudoku);
    return 0;
}