//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 20
#define MAX_WIDTH 20
#define ALIVE 1
#define DEAD 0

// Print the grid
void print_grid(int grid[MAX_LEN][MAX_WIDTH], int len, int width) {
    int i, j;
    for (i = 0; i < len; i++) {
        for (j = 0; j < width; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Initialize the grid with random values
void init_grid(int grid[MAX_LEN][MAX_WIDTH], int len, int width) {
    int i, j;
    for (i = 0; i < len; i++) {
        for (j = 0; j < width; j++) {
            grid[i][j] = (rand() % 2) == 0? ALIVE : DEAD;
        }
    }
}

// Apply the rules of the Game of Life
void next_step(int grid[MAX_LEN][MAX_WIDTH], int len, int width) {
    int i, j;
    for (i = 0; i < len; i++) {
        for (j = 0; j < width; j++) {
            // Count neighbors
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k >= 0 && i + k < len && j + l >= 0 && j + l < width) && (grid[i + k][j + l] == ALIVE)) {
                        count++;
                    }
                }
            }

            // Apply the rules
            if (grid[i][j] == ALIVE && (count < 2 || count > 3)) {
                grid[i][j] = DEAD;
            } else if (grid[i][j] == DEAD && count == 3) {
                grid[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    int len = MAX_LEN;
    int width = MAX_WIDTH;
    int grid[MAX_LEN][MAX_WIDTH];
    init_grid(grid, len, width);

    print_grid(grid, len, width);
    next_step(grid, len, width);
    printf("\n");
    print_grid(grid, len, width);
    return 0;
}