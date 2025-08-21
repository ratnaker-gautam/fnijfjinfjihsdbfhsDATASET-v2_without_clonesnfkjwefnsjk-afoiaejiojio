//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

void initialize_grid(bool grid[HEIGHT][WIDTH]) {
    // Initialize the grid with random living cells
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly set cells to alive (1) or dead (0)
        }
    }
}

void print_grid(bool grid[HEIGHT][WIDTH]) {
    // Clear the console
    printf("\033[H\033[J");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x]) {
                printf("O "); // Alive cell
            } else {
                printf(". "); // Dead cell
            }
        }
        printf("\n");
    }
}

int count_neighbors(bool grid[HEIGHT][WIDTH], int y, int x) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int ny = y + dy;
            int nx = x + dx;

            // Check bounds
            if (ny >= 0 && ny < HEIGHT && nx >= 0 && nx < WIDTH) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}

void update_grid(bool grid[HEIGHT][WIDTH]) {
    bool new_grid[HEIGHT][WIDTH] = {false}; // Create a new grid

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, y, x);

            // Apply the Game of Life rules
            if (grid[y][x]) { // Cell is currently alive
                new_grid[y][x] = (neighbors == 2 || neighbors == 3);
            } else { // Cell is currently dead
                new_grid[y][x] = (neighbors == 3);
            }
        }
    }

    // Copy new grid into the original grid
    memcpy(grid, new_grid, sizeof(bool) * HEIGHT * WIDTH);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    bool grid[HEIGHT][WIDTH];
    initialize_grid(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200ms
    }

    return 0;
}