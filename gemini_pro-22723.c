//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Initialize the grid with random values between -10 and 10.
void init_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 21 - 10;
        }
    }
}

// Print the grid to the console.
void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Update the grid based on the rules of the weather simulation.
void update_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Calculate the average temperature of the surrounding cells.
            int avg_temp = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLS) {
                        avg_temp += grid[i + k][j + l];
                    }
                }
            }
            avg_temp /= 9;

            // Update the cell's temperature based on the average temperature.
            grid[i][j] += (avg_temp - grid[i][j]) / 10;
        }
    }
}

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the grid.
    int grid[ROWS][COLS];
    init_grid(grid);

    // Print the initial grid.
    print_grid(grid);

    // Update the grid 10 times.
    for (int i = 0; i < 10; i++) {
        update_grid(grid);
    }

    // Print the final grid.
    print_grid(grid);

    return 0;
}