//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the grid
typedef struct {
    int alive;   // Whether the cell is alive or not
    int born;   // Whether the cell was born in the current generation
} cell_t;

// Array to store the grid
cell_t grid[WIDTH][HEIGHT];

// Function to initialize the grid with random values
void init_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) ? 1 : 0;
            grid[i][j].born = 0;
        }
    }
}

// Function to iterate through the grid and update the values
void update_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has not been born before, it stays alive
            if (grid[i][j].alive && !grid[i][j].born) {
                grid[i][j].alive = 1;
            }

            // If the cell is alive and has been born before, it dies if it has two or
            // more alive neighbors, and it stays alive if it has fewer than two alive
            // neighbors
            else if (grid[i][j].alive) {
                int alive_neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 || l == 0) {
                            continue;
                        }

                        if (grid[i + k][j + l].alive) {
                            alive_neighbors++;
                        }
                    }
                }

                if (alive_neighbors > 2) {
                    grid[i][j].alive = 0;
                } else {
                    grid[i][j].alive = 1;
                }
            }

            // If the cell is dead and has not been born before, it stays dead
            else if (!grid[i][j].alive) {
                grid[i][j].born = 0;
            }

            // If the cell is dead and has been born before, it stays dead
            else {
                grid[i][j].alive = 0;
            }
        }
    }
}

// Function to draw the grid
void draw_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    init_grid();

    for (int generation = 0; generation < 10; generation++) {
        update_grid();
        draw_grid();
        sleep(1); // Simulate time passing
    }

    return 0;
}