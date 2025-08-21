//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly assign 0 or 1
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console (works on Linux)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? 'O' : '.'); // O for alive, . for dead
        }
        printf("\n");
    }
}

int count_live_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip itself
            int new_x = x + i;
            int new_y = y + j;

            // Check bounds
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                count += grid[new_x][new_y];
            }
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int live_neighbors = count_live_neighbors(grid, i, j);
            if (grid[i][j] == 1) {
                // Any live cell with fewer than two live neighbors dies (underpopulation)
                // Any live cell with two or three live neighbors lives on to the next generation
                // Any live cell with more than three live neighbors dies (overpopulation)
                if (live_neighbors < 2 || live_neighbors > 3) {
                    new_grid[i][j] = 0;
                } else {
                    new_grid[i][j] = 1;
                }
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell (reproduction)
                if (live_neighbors == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }

    // Copy new_grid to grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator

    initialize_grid(grid);
    
    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}