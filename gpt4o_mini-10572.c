//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define ROWS 20
#define COLS 40

void initialize_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2; // Randomly assign live (1) or dead (0)
        }
    }
}

void display_grid(int grid[ROWS][COLS]) {
    system("clear"); // Clear the terminal screen (Linux specific)
    printf("Press Ctrl+C to exit.\n\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("■ "); // Live cell
            } else {
                printf("□ "); // Dead cell
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

void update_grid(int grid[ROWS][COLS]) {
    int new_grid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 1) { // Cell is alive
                new_grid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else { // Cell is dead
                new_grid[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid)); // Copy new grid to the original grid
}

int main() {
    int grid[ROWS][COLS];
    
    // Initialize the random number generator
    srand(time(NULL));

    initialize_grid(grid);

    while (1) {
        display_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}