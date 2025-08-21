//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
/*
 * A Game of Life implementation in C
 * In the spirit of Linus Torvalds
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define CELL_SIZE 10
#define MAX_ITERATIONS 100

#define CELL_ALIVE 1
#define CELL_DEAD 0

#define LIVE_NEIGHBORS 3
#define DIE_NEIGHBORS 2

typedef struct {
    int alive;
    int neighbors;
} cell_t;

void print_grid(cell_t grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_grid(cell_t grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
                        if (grid[i + k][j + l].alive) {
                            alive_neighbors++;
                        }
                    }
                }
            }
            if (alive_neighbors == LIVE_NEIGHBORS) {
                grid[i][j].alive = 1;
            } else if (alive_neighbors == DIE_NEIGHBORS) {
                grid[i][j].alive = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    cell_t grid[GRID_SIZE][GRID_SIZE];

    // Initialize the grid randomly
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i][j].alive = 1;
            } else {
                grid[i][j].alive = 0;
            }
            grid[i][j].neighbors = 0;
        }
    }

    // Print the initial state of the grid
    print_grid(grid);

    // Update the grid for a given number of iterations
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}