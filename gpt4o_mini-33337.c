//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize_grid(int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH], int new_grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    srand(time(NULL));  // Seed random number generator
    int grid[HEIGHT][WIDTH];
    int new_grid[HEIGHT][WIDTH];

    initialize_grid(grid);
    
    printf("Welcome to Conway's Game of Life!\n");
    printf("Watch the cells come to life!\n\n");

    while (1) {
        print_grid(grid);
        update_grid(grid, new_grid);

        // Copy new grid to current grid
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                grid[y][x] = new_grid[y][x];
            }
        }

        usleep(500000); // Delay for half a second
        printf("\033[H\033[J"); // Clear the screen
    }

    return 0;
}

// Initialize the grid with random cells
void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;  // Randomly assign 0 or 1
        }
    }
}

// Print the current state of the grid
void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                printf("◼ ");// Alive cell represented by a filled square
            } else {
                printf("◻ ");// Dead cell represented by an empty square
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Update the grid based on Game of Life rules
void update_grid(int grid[HEIGHT][WIDTH], int new_grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, x, y);

            if (grid[y][x] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[y][x] = 0; // Cell dies
                } else {
                    new_grid[y][x] = 1; // Cell stays alive
                }
            } else {
                if (neighbors == 3) {
                    new_grid[y][x] = 1; // Cell becomes alive
                } else {
                    new_grid[y][x] = 0; // Cell stays dead
                }
            }
        }
    }
}

// Count the number of alive neighbors for a cell
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int new_x = x + j;
            int new_y = y + i;

            // Check if neighbor is within bounds
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                count += grid[new_y][new_x];  
            }
        }
    }
    return count;
}