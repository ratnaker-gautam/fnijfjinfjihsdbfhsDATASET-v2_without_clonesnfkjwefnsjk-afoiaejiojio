//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void print_grid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[x + i][y + j] == 1) {
                count++;
            }
        }
    }
    return count;
}

void next_generation(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (neighbors == 2 || neighbors == 3) {
                grid[i][j] = 1;
            } else if (neighbors > 3) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

int main() {
    int grid[SIZE][SIZE];
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    int num_generations = 5;
    for (i = 0; i < num_generations; i++) {
        print_grid(grid);
        next_generation(grid);
    }
    return 0;
}