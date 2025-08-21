//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Structure to represent a cell in the game of life
struct cell {
    int x;
    int y;
    int alive;
};

// Function to draw the game of life grid
void draw_grid(struct cell grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the game of life grid
void update_grid(struct cell grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (grid[y][x].alive && (grid[y][x - 1].alive && grid[y][x + 1].alive) ||
                    (grid[y][x].alive && grid[y - 1][x].alive && grid[y + 1][x].alive)) {
                // If the cell is alive and has two or three alive neighbors, leave it alive
                grid[y][x].alive = 1;
            } else {
                // If the cell is alive and has less than two alive neighbors, die
                grid[y][x].alive = 0;
            }
        }
    }
}

// Function to simulate the game of life
void simulate_life(struct cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        draw_grid(grid);
        sleep(1); // simulate 1 second of game of life
    }
}

int main() {
    // Initialize the game of life grid
    struct cell grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].alive = rand() % 2;
        }
    }

    // Simulate the game of life for 100 seconds
    simulate_life(grid);

    return 0;
}