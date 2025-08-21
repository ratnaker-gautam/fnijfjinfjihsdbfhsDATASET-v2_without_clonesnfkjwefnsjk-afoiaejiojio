//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 50

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the terminal
}

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly assigning alive (1) or dead (0)
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(grid[y][x] ? "■ " : "■ ");
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    int neighbors[3] = {-1, 0, 1}; // For neighbor checking

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the center cell
            int ny = y + dy;
            int nx = x + dx;
            if (ny >= 0 && ny < HEIGHT && nx >= 0 && nx < WIDTH) {
                count += grid[ny][nx]; // Count only alive neighbors
            }
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH] = {0}; // Temporary grid to hold the next generation
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_neighbors(grid, y, x);
            if (grid[y][x] == 1) {
                new_grid[y][x] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0;
            } else {
                new_grid[y][x] = (alive_neighbors == 3) ? 1 : 0;
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[y][x] = new_grid[y][x]; // Update the grid with new values
}

void life_game() {
    int grid[HEIGHT][WIDTH];

    initialize_grid(grid);

    for (int gen = 0; gen < GENERATIONS; gen++) {
        clear_screen();
        printf("Generation: %d\n", gen);
        print_grid(grid);
        update_grid(grid);
        usleep(100000); // Sleep for 100 milliseconds for a smoother display
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    life_game();
    return 0;
}