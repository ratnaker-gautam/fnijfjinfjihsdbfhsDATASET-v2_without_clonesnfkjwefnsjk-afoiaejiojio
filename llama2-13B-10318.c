//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 20)

// Structure to represent a grid of cells
typedef struct {
    int cells[WINDOW_WIDTH][WINDOW_HEIGHT];
} grid_t;

// Function to initialize the grid with random values
void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cells[i][j] = (rand() % 2) - 1;
        }
    }
}

// Function to draw the grid
void draw_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the rules of the Game of Life
void update_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid->cells[i][j] == 1 &&
                    (grid->cells[i][j - 1] == 1 && grid->cells[i][j + 1] == 1) ||
                    (grid->cells[i][j - 1] == 1 && grid->cells[i][j + 1] == 1 && grid->cells[i][j + 2] == 1)) {
                grid->cells[i][j] = 1;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, die (underpopulation)
                if (grid->cells[i][j] == 1 && grid->cells[i][j - 1] == 0 && grid->cells[i][j + 1] == 0) {
                    grid->cells[i][j] = 0;
                }
                // If the cell is alive and has more than three alive neighbors, die (overpopulation)
                else if (grid->cells[i][j] == 1 && grid->cells[i][j - 1] == 1 && grid->cells[i][j + 1] == 1 && grid->cells[i][j + 2] == 1) {
                    grid->cells[i][j] = 0;
                }
                // If the cell is dead and has exactly three alive neighbors, come to life (reproduction)
                else if (grid->cells[i][j] == 0 && grid->cells[i][j - 1] == 1 && grid->cells[i][j + 1] == 1 && grid->cells[i][j + 2] == 1) {
                    grid->cells[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    grid_t grid;

    // Initialize the grid with random values
    init_grid(&grid);

    // Draw the grid
    draw_grid(&grid);

    // Update the grid based on the rules of the Game of Life
    update_grid(&grid);

    // Draw the updated grid
    draw_grid(&grid);

    return 0;
}