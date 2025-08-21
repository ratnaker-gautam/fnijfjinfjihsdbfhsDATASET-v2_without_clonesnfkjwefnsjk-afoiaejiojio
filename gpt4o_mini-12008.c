//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(bool grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = false; // Initialize all cells as dead
        }
    }
}

void print_grid(bool grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                printf("# "); // Live cell
            } else {
                printf(". "); // Dead cell
            }
        }
        printf("\n");
    }
}

int count_neighbors(bool grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int new_x = x + dx;
            int new_y = y + dy;
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                count += grid[new_x][new_y];
            }
        }
    }
    return count;
}

void update_grid(bool grid[HEIGHT][WIDTH]) {
    bool new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j]) {
                new_grid[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                new_grid[i][j] = (neighbors == 3);
            }
        }
    }
    // Copy new grid to original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    bool grid[HEIGHT][WIDTH];
    initialize_grid(grid);

    // Initialize a few cells for demonstration purposes
    grid[5][5] = true;
    grid[5][6] = true;
    grid[5][7] = true;
    grid[4][6] = true;
    grid[6][6] = true;

    while (true) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}