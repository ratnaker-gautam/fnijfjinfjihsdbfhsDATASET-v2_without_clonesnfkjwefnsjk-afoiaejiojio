//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly fill the grid
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x]) {
                printf("◼ "); // Alive cell
            } else {
                printf("◻ "); // Dead cell
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int new_y = (y + dy + HEIGHT) % HEIGHT; // Use wrapping
            int new_x = (x + dx + WIDTH) % WIDTH; // Use wrapping
            count += grid[new_y][new_x];
        }
    }
    return count;
}

void update(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_neighbors(grid, y, x);
            if (grid[y][x] == 1) {
                new_grid[y][x] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0; // Survival
            } else {
                new_grid[y][x] = (alive_neighbors == 3) ? 1 : 0; // Birth
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid)); // Copy new grid to original
}

int main(void) {
    srand(time(NULL)); // Seed random number generator

    int grid[HEIGHT][WIDTH];
    initialize(grid);

    while (1) {
        print_grid(grid);
        update(grid);
        usleep(200000); // Delay to slow down the visualization
    }

    return 0; // Return success
}