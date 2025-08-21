//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

// Structure to represent a cell in the game of life
typedef struct cell {
    int x;
    int y;
    int state;
} cell_t;

// Array to store the grid of cells
cell_t grid[WIDTH][HEIGHT];

// Function to initalize the grid with random values
void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].x = rand() % WIDTH;
            grid[i][j].y = rand() % HEIGHT;
            grid[i][j].state = (rand() % 2) ? 1 : 0; // Randomly set cells to alive or dead
        }
    }
}

// Function to draw the grid
void draw_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].state) {
                printf("O"); // Draw a circle for alive cells
            } else {
                printf("."); // Draw a period for dead cells
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the game of life rules
void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check the eight neighbors of the current cell
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue; // Skip diagonals
                    }
                    if (grid[i + k][j + l].state) {
                        alive_neighbors++;
                    }
                }
            }
            // Apply the game of life rules
            if (alive_neighbors < 2 && grid[i][j].state) {
                grid[i][j].state = 0; // If there are fewer than two alive neighbors, the cell dies
            } else if (alive_neighbors > 3) {
                grid[i][j].state = 0; // If there are more than three alive neighbors, the cell dies
            } else if (alive_neighbors == 2 && grid[i][j].state) {
                grid[i][j].state = 1; // If there are two alive neighbors and the current cell is alive, the cell stays alive
            } else {
                grid[i][j].state = 0; // Otherwise, the cell dies
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Initialize the random number generator
    init_grid();
    draw_grid();
    update_grid();
    while (1) {
        update_grid();
        draw_grid();
        sleep(1); // Update and draw the grid every second
    }
    return 0;
}