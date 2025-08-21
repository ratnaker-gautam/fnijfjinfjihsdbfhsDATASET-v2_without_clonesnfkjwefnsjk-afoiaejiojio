//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9

typedef struct {
    int value;
    bool is_visited;
} cell;

bool is_valid(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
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

bool solve_sudoku(int grid[SIZE][SIZE], int row, int col) {
    if (row >= SIZE) {
        return true;
    }

    if (col >= SIZE) {
        row++;
        col = 0;
    }

    cell current_cell = { .is_visited = false };

    for (int num = 1; num <= SIZE; num++) {
        if (!current_cell.is_visited && is_valid(grid, row, col, num)) {
            grid[row][col] = num;
            current_cell.is_visited = true;

            if (solve_sudoku(grid, row, col + 1)) {
                return true;
            }

            grid[row][col] = 0;
            current_cell.is_visited = false;
        }
    }

    return false;
}

void print_sudoku(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[SIZE][SIZE] = { 0 };

    // Generate a random Sudoku puzzle
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int num = rand() % (SIZE + 1);
            if (num == 0) {
                continue;
            }
            grid[i][j] = num;
        }
    }

    bool is_solved = false;

    while (!is_solved) {
        clock_t start = clock();
        is_solved = solve_sudoku(grid, 0, 0);
        clock_t end = clock();

        if (is_solved) {
            printf("Sudoku puzzle solved in %f seconds:\n",
                   (float)(end - start) / CLOCKS_PER_SEC);
            print_sudoku(grid);
        } else {
            printf("Failed to solve Sudoku puzzle.\n");
        }
    }

    return 0;
}