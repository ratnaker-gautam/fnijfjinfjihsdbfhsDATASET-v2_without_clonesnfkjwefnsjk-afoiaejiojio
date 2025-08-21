//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

int grid[GRID_SIZE][GRID_SIZE];
int next_grid[GRID_SIZE][GRID_SIZE];
int num_alive_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + GRID_SIZE) % GRID_SIZE][(y + j + GRID_SIZE) % GRID_SIZE] == 1) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int num_alive = num_alive_neighbors(i, j);
            if (grid[i][j] == 1 && (num_alive < 2 || num_alive > 3)) {
                next_grid[i][j] = 0;
            } else if (grid[i][j] == 0 && num_alive == 3) {
                next_grid[i][j] = 1;
            } else {
                next_grid[i][j] = grid[i][j];
            }
        }
    }
}

void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    while (1) {
        system("clear");
        print_grid(grid);
        next_generation();
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = next_grid[i][j];
            }
        }
        usleep(100000);
    }
    return 0;
}