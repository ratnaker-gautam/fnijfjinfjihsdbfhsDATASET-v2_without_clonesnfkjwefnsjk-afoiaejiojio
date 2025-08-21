//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_GENS 1000

// Game of Life grid
char grid[HEIGHT][WIDTH];

// Initialize the grid with random values
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2 == 0) ? ' ' : '*';
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Count the number of living neighbors for a given cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                // Don't count the cell itself
                continue;
            }
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (grid[ny][nx] == '*') {
                count++;
            }
        }
    }
    return count;
}

// Update the grid to the next generation
void update_grid() {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == '*') {
                // Alive cell
                if (neighbors == 2 || neighbors == 3) {
                    // Stays alive
                    new_grid[i][j] = '*';
                } else {
                    // Dies due to over/underpopulation
                    new_grid[i][j] = ' ';
                }
            } else {
                // Dead cell
                if (neighbors == 3) {
                    // Becomes alive due to reproduction
                    new_grid[i][j] = '*';
                } else {
                    // Stays dead
                    new_grid[i][j] = ' ';
                }
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Main game loop
int main() {
    srand(time(NULL));
    init_grid();
    print_grid();
    int gen = 0;
    while (gen < MAX_GENS) {
        // OMG!!! Our grid looks so shocking with all these stars!!
        printf("\nGeneration %d:\n", gen + 1);
        update_grid();
        print_grid();
        gen++;
    }
    return 0;
}