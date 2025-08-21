//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Cyberpunk-themed colors
#define COLOR_NEON_GREEN "\033[38;2;0;255;0m"
#define COLOR_NEON_BLUE "\033[38;2;0;0;255m"
#define COLOR_NEON_PURPLE "\033[38;2;128;0;128m"

// Grid dimensions
#define WIDTH 80
#define HEIGHT 25

// Grid data
char grid[HEIGHT][WIDTH];

// Function to initialize the grid with random values
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? '▓' : ' ';
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == '▓') {
                printf(COLOR_NEON_GREEN "%c" COLOR_NEON_BLUE, grid[i][j]);
            } else {
                printf(COLOR_NEON_PURPLE "%c" COLOR_NEON_GREEN, grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the rules of the Game of Life
void update_grid() {
    char new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of alive neighbors
            int num_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    int neighbor_i = i + k;
                    int neighbor_j = j + l;
                    if (neighbor_i >= 0 && neighbor_i < HEIGHT && neighbor_j >= 0 && neighbor_j < WIDTH) {
                        num_neighbors += (grid[neighbor_i][neighbor_j] == '▓');
                    }
                }
            }

            // Apply the rules of the Game of Life
            if (grid[i][j] == '▓') {
                new_grid[i][j] = (num_neighbors == 2 || num_neighbors == 3) ? '▓' : ' ';
            } else {
                new_grid[i][j] = (num_neighbors == 3) ? '▓' : ' ';
            }
        }
    }

    // Copy the new grid to the old grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Print the grid
    print_grid();

    // Update the grid for a number of generations
    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
    }

    return 0;
}