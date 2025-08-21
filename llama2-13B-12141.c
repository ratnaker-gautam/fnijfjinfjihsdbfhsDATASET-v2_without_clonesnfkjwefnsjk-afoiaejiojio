//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

// Struct to represent a cell in the grid
struct cell {
    int x;
    int y;
    int alive;
};

// Function to generate a random number between 0 and 1
int rand_num(void) {
    return (rand() % 100) / 100;
}

// Function to draw the grid
void draw_grid(struct cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the rules of the Game of Life
void update_grid(struct cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (grid[i][j].alive && (rand_num() < 2/3)) {
                // If the cell is alive and has two or three alive neighbors, leave it alive
                grid[i][j].alive = 1;
            } else if (grid[i][j].alive && (rand_num() < 1/2)) {
                // If the cell is alive and has less than two alive neighbors, kill it
                grid[i][j].alive = 0;
            } else if (!grid[i][j].alive && (rand_num() < 1/2)) {
                // If the cell is dead and has three alive neighbors, bring it to life
                grid[i][j].alive = 1;
            }
        }
    }
}

int main(void) {
    // Initialize the grid with random values
    struct cell grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].alive = rand_num();
        }
    }

    // Draw the initial grid
    draw_grid(grid);

    // Update the grid repeatedly
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        draw_grid(grid);
    }

    return 0;
}