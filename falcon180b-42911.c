//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // Width and height of the grid
#define NEIGHBORS 8 // Number of neighbors to consider

int grid[SIZE][SIZE]; // The game of life grid
int next_grid[SIZE][SIZE]; // The next generation grid

void initialize_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // Randomly initialize the grid
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = (x + i + SIZE) % SIZE;
            int ny = (y + j + SIZE) % SIZE;
            count += grid[nx][ny];
        }
    }
    next_grid[x][y] = count == 3 || (count == 2 && grid[x][y] == 1);
}

void next_generation() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            count_neighbors(i, j);
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = next_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    while (1) {
        print_grid();
        next_generation();
        usleep(100000); // Sleep for 100ms
    }
    return 0;
}