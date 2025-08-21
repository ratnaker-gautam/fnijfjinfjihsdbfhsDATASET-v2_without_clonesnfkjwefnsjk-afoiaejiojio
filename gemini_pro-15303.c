//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Grid dimensions
#define WIDTH 80
#define HEIGHT 25

// Cell states
#define DEAD 0
#define ALIVE 1

// Initialize grid
int grid[HEIGHT][WIDTH];

// Function to print grid
void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x] ? 'O' : ' ');
        }
        printf("\n");
    }
}

// Function to update grid
void update_grid() {
    int new_grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int count = 0;

            // Count living neighbors
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }

                    int nx = (x + dx + WIDTH) % WIDTH;
                    int ny = (y + dy + HEIGHT) % HEIGHT;

                    if (grid[ny][nx] == ALIVE) {
                        count++;
                    }
                }
            }

            // Update cell
            if (grid[y][x] == ALIVE) {
                if (count == 2 || count == 3) {
                    new_grid[y][x] = ALIVE;
                } else {
                    new_grid[y][x] = DEAD;
                }
            } else {
                if (count == 3) {
                    new_grid[y][x] = ALIVE;
                } else {
                    new_grid[y][x] = DEAD;
                }
            }
        }
    }

    // Copy new grid to grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

// Main function
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Randomly initialize grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;
        }
    }

    // Print initial grid
    print_grid();

    // Run simulation
    int generation = 0;
    char input;
    while (1) {
        generation++;

        // Update grid
        update_grid();

        // Print updated grid
        printf("Generation %d\n", generation);
        print_grid();

        // Wait for user input to continue
        printf("Press any key to continue, or q to quit: ");
        input = getchar();
        if (input == 'q') {
            break;
        }
    }

    return 0;
}