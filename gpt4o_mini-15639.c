//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = rand() % 2; // Randomly populate the grid with 0s and 1s
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1)
                printf("██"); // Alive cell
            else
                printf("  "); // Dead cell
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH)
                count += grid[newX][newY];
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                new_grid[i][j] = 0; // Cell dies
            } else if (grid[i][j] == 0 && neighbors == 3) {
                new_grid[i][j] = 1; // Cell becomes alive
            } else {
                new_grid[i][j] = grid[i][j]; // Remain the same
            }
        }
    }
    memcpy(grid, new_grid, sizeof(new_grid)); // Copy the new grid
}

int main() {
    int grid[HEIGHT][WIDTH];
    srand((unsigned int)time(NULL)); // Seed the random number generator

    initialize(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200ms for visible updates
    }

    return 0;
}