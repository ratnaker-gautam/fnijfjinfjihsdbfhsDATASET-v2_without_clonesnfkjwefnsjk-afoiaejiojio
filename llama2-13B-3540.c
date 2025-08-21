//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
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

// Define the grid initialization function
void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->alive[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Define the game of life update function
void update_grid(grid_t *grid) {
    int i, j, alive_neighbors = 0;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Count the number of alive neighbors
            if (grid->alive[i][j]) {
                alive_neighbors += count_alive_neighbors(grid, i, j);
            }
        }
    }

    // Apply the game of life rules
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->alive[i][j]) {
                // If the cell is alive and has 2 or 3 alive neighbors, keep it alive
                if (alive_neighbors >= 2 && alive_neighbors <= 3) {
                    grid->alive[i][j] = ALIVE;
                } else {
                    grid->alive[i][j] = DEAD;
                }
            }
        }
    }
}

// Define the count alive neighbors function
int count_alive_neighbors(grid_t *grid, int i, int j) {
    int count = 0;

    // Count the number of alive neighbors in the north, south, east, and west directions
    if (grid->alive[i-1][j] == ALIVE) {
        count++;
    }
    if (grid->alive[i+1][j] == ALIVE) {
        count++;
    }
    if (grid->alive[i][j-1] == ALIVE) {
        count++;
    }
    if (grid->alive[i][j+1] == ALIVE) {
        count++;
    }

    return count;
}

int main() {
    grid_t *grid = malloc(sizeof(grid_t));
    init_grid(grid);

    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        printf("Grid after iteration %d:\n", i);
        print_grid(grid);
    }

    return 0;
}

// Define the print_grid function
void print_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", grid->alive[i][j]);
        }
        printf("\n");
    }
}