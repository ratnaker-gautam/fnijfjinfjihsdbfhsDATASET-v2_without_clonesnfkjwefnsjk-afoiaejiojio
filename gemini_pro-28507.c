//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 2D array to store the grid
char grid[20][20];

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            grid[i][j] = ' ';
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of living neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;

    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < 20 && j >= 0 && j < 20 && (i != x || j != y) && grid[i][j] == '*') {
                count++;
            }
        }
    }

    return count;
}

// Function to update the grid
void update_grid() {
    char temp_grid[20][20];

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            int neighbors = count_neighbors(i, j);

            if (grid[i][j] == ' ') {
                if (neighbors == 3) {
                    temp_grid[i][j] = '*';
                } else {
                    temp_grid[i][j] = ' ';
                }
            } else if (grid[i][j] == '*') {
                if (neighbors == 2 || neighbors == 3) {
                    temp_grid[i][j] = '*';
                } else {
                    temp_grid[i][j] = ' ';
                }
            }
        }
    }

    memcpy(grid, temp_grid, sizeof(grid));
}

int main() {
    // Initialize the grid
    init_grid();

    // Set some initial cells to be alive
    grid[10][10] = '*';
    grid[10][11] = '*';
    grid[10][12] = '*';

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Update the grid 10 times
    for (int i = 0; i < 10; i++) {
        printf("\n");
        printf("Grid after %d updates:\n", i + 1);
        update_grid();
        print_grid();
    }

    return 0;
}