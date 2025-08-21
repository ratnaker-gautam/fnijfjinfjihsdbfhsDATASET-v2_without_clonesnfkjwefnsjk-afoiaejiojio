//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 30

// Retro-style game of life grid
int grid[WIDTH][HEIGHT];

// Game of life rules
#define ALIVE 1
#define DEAD 0

// Function to draw the grid
void draw_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == ALIVE) {
                printf("O ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        // Cell is alive and has no neighbors, keep it alive
                        grid[i][j] = ALIVE;
                    } else if (grid[i + k][j + l] == ALIVE) {
                        // Cell is alive and has a living neighbor, keep it alive
                        grid[i][j] = ALIVE;
                    } else {
                        // Cell is alive and has a dead neighbor, flip it
                        grid[i][j] = DEAD;
                    }
                    alive_neighbors++;
                }
            }
            if (alive_neighbors == 2 || alive_neighbors == 3) {
                // Cell is alive and has the right number of neighbors, keep it alive
                grid[i][j] = ALIVE;
            } else {
                // Cell is alive and has too few or too many neighbors, flip it
                grid[i][j] = DEAD;
            }
        }
    }
}

int main() {
    // Initialize the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = DEAD;
        }
    }

    // Draw the initial grid
    draw_grid();

    // Update the grid 50 times
    for (int i = 0; i < 50; i++) {
        update_grid();
    }

    // Draw the final grid
    draw_grid();

    return 0;
}