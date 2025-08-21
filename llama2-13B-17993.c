//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 1000
#define HEIGHT 1000

// Define the grid size and the number of generations to run
#define GRID_SIZE (WIDTH * HEIGHT)
#define GENERATIONS 100

// Define the cell struct
typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

// Define the grid array
cell_t grid[GRID_SIZE];

// Function to print the grid
void print_grid(cell_t grid[], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (grid[i * size + j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid(cell_t grid[], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            // Check the neighbor count for the current cell
            int neighbors = 0;
            if (i - 1 >= 0 && grid[i - 1 * size + j].alive) {
                neighbors++;
            }
            if (i + 1 < size && grid[i + 1 * size + j].alive) {
                neighbors++;
            }
            if (j - 1 >= 0 && grid[i * size + j - 1].alive) {
                neighbors++;
            }
            if (j + 1 < size && grid[i * size + j + 1].alive) {
                neighbors++;
            }
            // Update the cell based on the number of alive neighbors
            if (neighbors < 2) {
                grid[i * size + j].alive = 0;
            } else if (neighbors > 3) {
                grid[i * size + j].alive = 0;
            } else {
                grid[i * size + j].alive = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize the grid with random values
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i].alive = (rand() % 2) ? 1 : 0;
    }

    // Print the initial grid
    print_grid(grid, GRID_SIZE);

    // Run the simulation for the specified number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        update_grid(grid, GRID_SIZE);
    }

    // Print the final grid
    print_grid(grid, GRID_SIZE);

    return 0;
}