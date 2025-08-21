//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: protected
/*
 * Game of Life in C - Protected Style
 */

#include <stdio.h>
#include <stdlib.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CELLS (NUM_ROWS * NUM_COLS)

typedef struct {
    int alive;
} Cell;

void print_grid(Cell grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (grid[i][j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void update_grid(Cell grid[NUM_ROWS][NUM_COLS]) {
    Cell new_grid[NUM_ROWS][NUM_COLS];

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int alive_neighbors = 0;

            // Check all 8 neighbors
            for (int k = i - 1; k <= i + 1; k++) {
                for (int l = j - 1; l <= j + 1; l++) {
                    if (k >= 0 && k < NUM_ROWS && l >= 0 && l < NUM_COLS) {
                        if (grid[k][l].alive) {
                            alive_neighbors++;
                        }
                    }
                }
            }

            // Apply rules
            if (grid[i][j].alive) {
                if (alive_neighbors < 2) {
                    new_grid[i][j].alive = 0;
                } else if (alive_neighbors > 3) {
                    new_grid[i][j].alive = 0;
                } else {
                    new_grid[i][j].alive = 1;
                }
            } else {
                if (alive_neighbors == 3) {
                    new_grid[i][j].alive = 1;
                } else {
                    new_grid[i][j].alive = 0;
                }
            }
        }
    }

    // Update the grid
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j].alive = new_grid[i][j].alive;
        }
    }
}

int main() {
    Cell grid[NUM_ROWS][NUM_COLS];

    // Initialize the grid
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j].alive = 0;
        }
    }

    // Randomly set a few cells to alive
    for (int i = 0; i < NUM_CELLS / 2; i++) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;
        grid[row][col].alive = 1;
    }

    // Print the initial grid
    print_grid(grid);

    // Update the grid
    for (int i = 0; i < 10; i++) {
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}