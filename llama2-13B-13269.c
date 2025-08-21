//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 500

// Structure to represent a cell
typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

// Function to print the grid
void print_grid(cell_t grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid(cell_t grid[WIDTH][HEIGHT], int generations) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (grid[i][j].alive && (grid[i][j - 1].alive || grid[i][j + 1].alive || grid[i - 1][j].alive || grid[i + 1][j].alive)) {
                // If so, leave the cell alive
                grid[i][j].alive = 1;
            } else {
                // If not, kill the cell
                grid[i][j].alive = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Create the grid
    cell_t grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].alive = (rand() % 2) == 0;
        }
    }

    // Run the game of life
    for (int generations = 0; generations < 100; generations++) {
        update_grid(grid, generations);
        print_grid(grid);
        printf("Generation %d\n", generations);
    }

    return 0;
}