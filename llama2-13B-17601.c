//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 32
#define CELL_SIZE 5
#define MAX_GENERATIONS 100

// Structure to represent a grid of cells
typedef struct cell {
    int x; // Position of the cell in the grid
    int y;
    int state; // Current state of the cell (alive or dead)
} cell_t;

// Function to initialize the grid with random cells
void init_grid(cell_t** grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int x = i * CELL_SIZE;
            int y = j * CELL_SIZE;
            cell_t* cell = grid[i * HEIGHT + j];
            cell->x = x;
            cell->y = y;
            cell->state = (rand() % 2) ? 1 : 0; // Alive with 50% chance
        }
    }
}

// Function to draw the grid
void draw_grid(cell_t** grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int x = i * CELL_SIZE;
            int y = j * CELL_SIZE;
            if (grid[i * HEIGHT + j]->state) {
                printf("   "); // Alive cell
            } else {
                printf("   "); // Dead cell
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the Game of Life rules
void update_grid(cell_t** grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int x = i * CELL_SIZE;
            int y = j * CELL_SIZE;
            cell_t* cell = grid[i * HEIGHT + j];
            int neighbors = 0;
            if (i - 1 >= 0 && grid[i - 1 * HEIGHT + j]->state) {
                neighbors++;
            }
            if (i + 1 < WIDTH && grid[i + 1 * HEIGHT + j]->state) {
                neighbors++;
            }
            if (j - 1 >= 0 && grid[i * HEIGHT + j - 1]->state) {
                neighbors++;
            }
            if (j + 1 < HEIGHT && grid[i * HEIGHT + j + 1]->state) {
                neighbors++;
            }
            cell->state = (neighbors == 2 || neighbors == 3) ? 1 : 0;
        }
    }
}

// Main function
int main() {
    cell_t** grid = calloc(WIDTH * HEIGHT, sizeof(cell_t));
    init_grid(grid);
    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        update_grid(grid);
        draw_grid(grid);
        printf("Generation %d\n", generation);
    }
    free(grid);
    return 0;
}