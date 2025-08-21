//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int grid[8][8];
    int alive_neighbours[8][8];
    int grid_size = 8;
    int i, j;

    // Initialize the grid
    for (i = 0; i < grid_size; i++) {
        for (j = 0; j < grid_size; j++) {
            grid[i][j] = rand() % 2;
            alive_neighbours[i][j] = 0;
        }
    }

    // Print the initial grid
    printf("Initial Grid:\n");
    for (i = 0; i < grid_size; i++) {
        for (j = 0; j < grid_size; j++) {
            if (grid[i][j] == 1)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }

    // Simulate the Game of Life
    while (1) {
        for (i = 0; i < grid_size; i++) {
            for (j = 0; j < grid_size; j++) {
                int num_alive_neighbours = 0;
                if (i > 0 && j > 0 && grid[i - 1][j - 1] == 1)
                    num_alive_neighbours++;
                if (i > 0 && grid[i - 1][j] == 1)
                    num_alive_neighbours++;
                if (i > 0 && j < grid_size - 1 && grid[i - 1][j + 1] == 1)
                    num_alive_neighbours++;
                if (i > 0 && j == grid_size - 1 && grid[i - 1][0] == 1)
                    num_alive_neighbours++;
                if (i < grid_size - 1 && j > 0 && grid[i + 1][j - 1] == 1)
                    num_alive_neighbours++;
                if (i < grid_size - 1 && grid[i + 1][j] == 1)
                    num_alive_neighbours++;
                if (i < grid_size - 1 && j < grid_size - 1 && grid[i + 1][j + 1] == 1)
                    num_alive_neighbours++;
                if (i < grid_size - 1 && j == grid_size - 1 && grid[i + 1][0] == 1)
                    num_alive_neighbours++;

                if (grid[i][j] == 1 && num_alive_neighbours < 2) {
                    grid[i][j] = 0;
                    alive_neighbours[i][j] = 0;
                } else if (grid[i][j] == 1 && num_alive_neighbours == 2 || num_alive_neighbours == 3) {
                    grid[i][j] = 1;
                    alive_neighbours[i][j] = num_alive_neighbours;
                } else if (grid[i][j] == 0 && num_alive_neighbours == 3) {
                    grid[i][j] = 1;
                    alive_neighbours[i][j] = num_alive_neighbours;
                }
            }
        }

        // Print the new grid
        printf("New Grid:\n");
        for (i = 0; i < grid_size; i++) {
            for (j = 0; j < grid_size; j++) {
                if (grid[i][j] == 1)
                    printf("*");
                else
                    printf(" ");
            }
            printf("\n");
        }

        printf("\n");
    }

    return 0;
}