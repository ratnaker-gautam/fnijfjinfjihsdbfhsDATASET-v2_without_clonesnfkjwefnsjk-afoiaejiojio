//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

// Structure to represent a grid cell
typedef struct {
    int alive;  // Whether the cell is alive or not
    int born;   // Whether the cell was born this turn
} cell_t;

// Function to initialize the grid with random values
void init_grid(cell_t *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i * HEIGHT + j].alive = rand() % 2;
            grid[i * HEIGHT + j].born = 0;
        }
    }
}

// Function to apply the game of life rules
void apply_rules(cell_t *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i * HEIGHT + j].alive &&
                    (grid[i * HEIGHT + j - 1].alive && grid[i * HEIGHT + j + 1].alive) ||
                    (grid[i * HEIGHT + j - WIDTH].alive && grid[i * HEIGHT + j + WIDTH].alive)) {
                grid[i * HEIGHT + j].alive = 1;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, die
                if (grid[i * HEIGHT + j].alive && grid[i * HEIGHT + j - 1].alive && grid[i * HEIGHT + j + 1].alive) {
                    grid[i * HEIGHT + j].alive = 0;
                }
                // If the cell is dead and has exactly three alive neighbors, come to life
                else if (!grid[i * HEIGHT + j].alive && grid[i * HEIGHT + j - 1].alive && grid[i * HEIGHT + j + 1].alive && grid[i * HEIGHT + j - WIDTH].alive && grid[i * HEIGHT + j + WIDTH].alive) {
                    grid[i * HEIGHT + j].alive = 1;
                }
            }
            grid[i * HEIGHT + j].born = 0;
        }
    }
}

int main() {
    cell_t grid[WIDTH * HEIGHT];
    init_grid(grid);

    // Create a clock to measure the time taken by the program
    clock_t start, end;
    double time_taken;
    start = clock();

    for (int i = 0; i < 1000; i++) {
        apply_rules(grid);
    }

    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the final state of the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i * HEIGHT + j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }

    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}