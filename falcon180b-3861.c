//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void init_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int grid[SIZE][SIZE]) {
    int new_grid[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int alive_neighbours = 0;

            if (i > 0 && grid[i-1][j]) {
                alive_neighbours++;
            }
            if (i < SIZE-1 && grid[i+1][j]) {
                alive_neighbours++;
            }
            if (j > 0 && grid[i][j-1]) {
                alive_neighbours++;
            }
            if (j < SIZE-1 && grid[i][j+1]) {
                alive_neighbours++;
            }

            if (grid[i][j]) {
                if (alive_neighbours < 2 || alive_neighbours > 3) {
                    new_grid[i][j] = 0;
                } else {
                    new_grid[i][j] = 1;
                }
            } else {
                if (alive_neighbours == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    int grid[SIZE][SIZE];
    init_grid(grid);

    while (1) {
        print_grid(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}