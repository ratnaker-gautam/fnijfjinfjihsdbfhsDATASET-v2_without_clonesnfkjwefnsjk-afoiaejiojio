//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Grid of cells
char grid[HEIGHT][WIDTH];

// Initialize the grid with random values
void init_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? '#' : ' ';
        }
    }
}

// Print the grid to the console
void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}

// Count the number of living neighbors for a given cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Don't count the cell itself
            if (grid[y + i][x + j] == '#') count++;
        }
    }
    return count;
}

// Update the grid to the next generation
void update_grid() {
    // Create a new grid to store the next generation
    char new_grid[HEIGHT][WIDTH];

    // Iterate over all cells in the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Count the number of living neighbors
            int neighbors = count_neighbors(x, y);

            // Apply the rules of the Game of Life to determine the state of the cell in the next generation
            if (grid[y][x] == '#') {
                // A live cell with fewer than two or more than three living neighbors dies
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[y][x] = ' ';
                } else {
                    // A live cell with two or three living neighbors survives
                    new_grid[y][x] = '#';
                }
            } else {
                // A dead cell with exactly three living neighbors is born
                if (neighbors == 3) {
                    new_grid[y][x] = '#';
                } else {
                    // A dead cell with fewer or more than three living neighbors remains dead
                    new_grid[y][x] = ' ';
                }
            }
        }
    }

    // Copy the new grid to the old grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Print the initial grid
    print_grid();

    // Loop forever, updating the grid and printing it to the console
    while (1) {
        update_grid();
        print_grid();

        // Sleep for 50 milliseconds to slow down the animation
        usleep(50000);
    }

    return 0;
}