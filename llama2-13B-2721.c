//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Define the game of life rules
#define ALIVE 1
#define DEAD 0

// Define the grid structure
typedef struct {
    int alive[WIDTH][HEIGHT];
} grid_t;

// Define the game of life functions
void init_grid(grid_t *grid);
void update_grid(grid_t *grid);
void draw_grid(grid_t *grid);

// Initialize the grid with random values
void init_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->alive[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Update the grid based on the game of life rules
void update_grid(grid_t *grid) {
    int i, j, alive_neighbors = 0;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->alive[i][j] == ALIVE) {
                // Count the number of alive neighbors
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 || l == 0) {
                            continue;
                        }
                        if (grid->alive[i + k][j + l] == ALIVE) {
                            alive_neighbors++;
                        }
                    }
                }
                // Apply the game of life rules
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    grid->alive[i][j] = DEAD;
                } else {
                    grid->alive[i][j] = ALIVE;
                }
            }
        }
    }
}

// Draw the grid
void draw_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->alive[i][j] == ALIVE) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    grid_t grid;
    init_grid(&grid);
    update_grid(&grid);
    draw_grid(&grid);
    return 0;
}