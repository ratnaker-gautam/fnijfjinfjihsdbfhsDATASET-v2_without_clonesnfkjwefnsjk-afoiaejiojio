//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Function declarations
void initialize_grid(int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);
void clear_screen();

// Entry point of the program
int main() {
    int grid[HEIGHT][WIDTH];

    initialize_grid(grid);

    while (1) {
        clear_screen();
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Delay for visibility (200ms)
    }

    return 0;
}

// Initialize the grid with a random configuration
void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly fill with 0s and 1s
        }
    }
}

// Print the current state of the grid to the console
void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                printf("█"); // Alive cell
            } else {
                printf(" "); // Dead cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Update the grid based on the rules of the Game of Life
void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_neighbors(grid, x, y);
            // Apply the rules of the Game of Life
            if (grid[y][x] == 1) {
                new_grid[y][x] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0;
            } else {
                new_grid[y][x] = (alive_neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy the new grid back to the original grid
    memcpy(grid, new_grid, sizeof(new_grid));
}

// Count alive neighbors of a given cell
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip self
            int new_x = x + dx;
            int new_y = y + dy;
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                count += grid[new_y][new_x];
            }
        }
    }
    return count;
}

// Clear the console screen
void clear_screen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}