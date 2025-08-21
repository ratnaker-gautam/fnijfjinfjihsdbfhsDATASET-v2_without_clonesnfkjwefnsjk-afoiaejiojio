//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define POROSITY 0.5

// Function to initialize the grid with random values
void init_grid(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

// Function to check if a cell is open
int is_open(int grid[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    if (grid[y][x] == 0) {
        return 1;
    }
    return 0;
}

// Function to check if a cell is full
int is_full(int grid[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    if (grid[y][x] == 1) {
        return 1;
    }
    return 0;
}

// Function to check the neighbors of a cell
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (is_open(grid, x + i, y + j)) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the grid
void update_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (is_full(grid, i, j)) {
                int neighbors = count_neighbors(grid, i, j);
                if (neighbors < 2) {
                    grid[i][j] = 0;
                }
            } else if (is_open(grid, i, j)) {
                int neighbors = count_neighbors(grid, i, j);
                if (neighbors == 3) {
                    grid[i][j] = 1;
                }
            }
        }
    }
}

// Function to print the grid
void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid
    int grid[HEIGHT][WIDTH];
    init_grid(grid);

    // Percolation simulation
    int iterations = 0;
    while (iterations < 100) {
        printf("Iteration %d\n", iterations);
        print_grid(grid);
        update_grid(grid);
        iterations++;
    }

    return 0;
}