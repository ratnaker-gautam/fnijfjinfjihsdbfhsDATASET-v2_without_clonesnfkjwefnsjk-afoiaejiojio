//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 1000
#define PROB 0.5

void init(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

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
    if (x > 0 && grid[x - 1][y] == 1)
        count++;
    if (x < SIZE - 1 && grid[x + 1][y] == 1)
        count++;
    if (y > 0 && grid[x][y - 1] == 1)
        count++;
    if (y < SIZE - 1 && grid[x][y + 1] == 1)
        count++;
    return count;
}

void percolate(int grid[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
        return;
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
    }
}

int main() {
    int grid[SIZE][SIZE];
    init(grid);
    srand(time(NULL));
    int x, y, count = 0;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (count_neighbors(grid, x, y) == 1) {
            grid[x][y] = 1;
            count++;
        }
    }
    printf("Initial grid:\n");
    print_grid(grid);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                percolate(grid, i, j);
            }
        }
    }
    printf("\nFinal grid:\n");
    print_grid(grid);
    return 0;
}