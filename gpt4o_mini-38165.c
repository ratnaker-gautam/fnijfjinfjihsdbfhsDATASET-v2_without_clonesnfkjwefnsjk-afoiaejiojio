//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize_grid(int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];

    printf("🎉 Welcome to the Game of Life! 🎉\n");
    printf("Let's have some fun with cells!\n");

    initialize_grid(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        printf("Next generation in 1 second...\n");
        sleep(1);
        system("clear");  // Clear the console for a fresh view
    }

    return 0;
}

// Function to initialize the grid with random cells
void initialize_grid(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly fill grid with 0s and 1s
        }
    }
}

// Function to print the grid in a cheery way
void print_grid(int grid[HEIGHT][WIDTH]) {
    printf("🌼 Current Generation 🌼\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("🔵 "); // Live cell
            } else {
                printf("⚪ ");  // Dead cell
            }
        }
        printf("\n");
    }
    printf("🎈 🎈 🎈 🎈 🎈 🎈 🎈 🎈 🎈 🎈 🎈 🎈\n");
}

// Function to update the grid based on the rules of Game of Life
void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH] = {0}; // Temporary grid for the new state

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);

            // Apply the rules of life
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                new_grid[i][j] = 0; // Cell dies
            } else if (grid[i][j] == 1 && (neighbors == 2 || neighbors == 3)) {
                new_grid[i][j] = 1; // Cell survives
            } else if (grid[i][j] == 0 && neighbors == 3) {
                new_grid[i][j] = 1; // Cell becomes alive
            }
        }
    }

    // Copy the new grid to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Function to count the live neighbors of a cell
int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int new_x = x + i;
            int new_y = y + j;
            // Check if within grid bounds
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                count += grid[new_x][new_y]; // Increment count of live neighbors
            }
        }
    }
    return count;
}