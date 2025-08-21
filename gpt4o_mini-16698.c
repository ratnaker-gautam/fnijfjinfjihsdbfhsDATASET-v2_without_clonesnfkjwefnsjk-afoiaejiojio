//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize(int grid[HEIGHT][WIDTH]);
void display(int grid[HEIGHT][WIDTH]);
void update(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);
void clone_grid(int source[HEIGHT][WIDTH], int destination[HEIGHT][WIDTH]);

int main() {
    int grid[HEIGHT][WIDTH];
    int next_gen[HEIGHT][WIDTH];

    srand(time(NULL));
    initialize(grid);
  
    printf("Welcome to the shocking Game of Life!\n");
    
    while (1) {
        display(grid);
        update(grid);
        sleep(1); // Pausing for a moment to shock you with the changes!
    }

    return 0;
}

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;  // Randomly choosing alive(1) or dead(0)
        }
    }
}

void display(int grid[HEIGHT][WIDTH]) {
    system("clear");  // Clear the console for shocking effect
    printf("Current Generation:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                printf("⏺ ");  // Alive cell symbol
            } else {
                printf("⚪ ");  // Dead cell symbol
            }
        }
        printf("\n");
    }
}

void update(int grid[HEIGHT][WIDTH]) {
    int next_gen[HEIGHT][WIDTH];
    clone_grid(grid, next_gen);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, x, y);
            if (grid[y][x] == 1) {
                // Cell is alive: it dies if it has fewer than 2 or more than 3 neighbors
                if (neighbors < 2 || neighbors > 3) {
                    next_gen[y][x] = 0; // Cell dies
                }
            } else {
                // Cell is dead: it becomes alive if exactly 3 neighbors
                if (neighbors == 3) {
                    next_gen[y][x] = 1; // Cell comes to life
                }
            }
        }
    }
    clone_grid(next_gen, grid);
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Exclude the cell itself
            int new_x = x + j;
            int new_y = y + i;

            // Check if the neighbor is within bounds
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                count += grid[new_y][new_x]; // Count if alive
            }
        }
    }
    return count;
}

void clone_grid(int source[HEIGHT][WIDTH], int destination[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            destination[y][x] = source[y][x];
        }
    }
}