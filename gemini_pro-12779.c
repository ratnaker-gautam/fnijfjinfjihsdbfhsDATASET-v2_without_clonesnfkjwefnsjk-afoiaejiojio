//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE '#'
#define DEAD '.'

void init_grid(bool grid[HEIGHT][WIDTH]);
void print_grid(bool grid[HEIGHT][WIDTH]);
void update_grid(bool grid[HEIGHT][WIDTH]);
bool is_alive(bool grid[HEIGHT][WIDTH], int x, int y);
int count_neighbors(bool grid[HEIGHT][WIDTH], int x, int y);

int main() {
    // Initialize the grid
    bool grid[HEIGHT][WIDTH];
    init_grid(grid);

    // Print the initial grid
    print_grid(grid);

    // Run the game loop
    while (true) {
        // Update the grid
        update_grid(grid);

        // Print the updated grid
        print_grid(grid);

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}

void init_grid(bool grid[HEIGHT][WIDTH]) {
    // Initialize the grid with random values
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid(bool grid[HEIGHT][WIDTH]) {
    // Clear the screen
    system("clear");

    // Print the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? ALIVE : DEAD);
        }
        printf("\n");
    }
}

void update_grid(bool grid[HEIGHT][WIDTH]) {
    // Create a temporary grid to store the updated values
    bool temp_grid[HEIGHT][WIDTH];

    // Update each cell
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of living neighbors
            int neighbors = count_neighbors(grid, i, j);

            // Apply the rules of the Game of Life
            if (grid[i][j]) {
                // If a living cell has less than two or more than three living neighbors, it dies.
                temp_grid[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                // If a dead cell has exactly three living neighbors, it becomes alive.
                temp_grid[i][j] = (neighbors == 3);
            }
        }
    }

    // Copy the temporary grid to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = temp_grid[i][j];
        }
    }
}

bool is_alive(bool grid[HEIGHT][WIDTH], int x, int y) {
    // Check if the cell is within the bounds of the grid
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return false;
    }

    // Return the value of the cell
    return grid[x][y];
}

int count_neighbors(bool grid[HEIGHT][WIDTH], int x, int y) {
    // Count the number of living neighbors
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Check if the neighbor is alive
            if (is_alive(grid, x + i, y + j)) {
                neighbors++;
            }
        }
    }

    // Return the number of living neighbors
    return neighbors;
}