//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Initialize the grid with random values
void init_grid(int grid[][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 256;
        }
    }
}

// Update the grid based on the Fibonacci sequence
void update_grid(int grid[][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == 0 || j == 0) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = (grid[i - 1][j] + grid[i][j - 1]) % 256;
            }
        }
    }
}

// Print the grid to the screen
void print_grid(int grid[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%02x ", grid[j][i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int grid[WIDTH][HEIGHT];

    init_grid(grid);

    while (1) {
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}