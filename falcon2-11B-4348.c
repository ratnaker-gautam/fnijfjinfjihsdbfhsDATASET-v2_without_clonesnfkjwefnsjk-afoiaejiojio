//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 30
#define HEIGHT 20

int main() {
    int i, j, num_live_neighbors;
    char grid[HEIGHT][WIDTH];

    // Initialize grid with random cells
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = '.';
        }
    }

    // Simulate the Game of Life
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            // Count live neighbors
            num_live_neighbors = 0;
            if (i > 0 && grid[i - 1][j] == '#') {
                num_live_neighbors++;
            }
            if (i < HEIGHT - 1 && grid[i + 1][j] == '#') {
                num_live_neighbors++;
            }
            if (j > 0 && grid[i][j - 1] == '#') {
                num_live_neighbors++;
            }
            if (j < WIDTH - 1 && grid[i][j + 1] == '#') {
                num_live_neighbors++;
            }

            // Update cell based on rules
            if (grid[i][j] == '#' && (num_live_neighbors < 2 || num_live_neighbors > 3)) {
                grid[i][j] = '.';
            } else if (grid[i][j] == '.' && num_live_neighbors == 3) {
                grid[i][j] = '#';
            }
        }
    }

    // Print the grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}