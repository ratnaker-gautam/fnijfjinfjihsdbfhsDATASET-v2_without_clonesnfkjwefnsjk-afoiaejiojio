//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define RADIUS 3

typedef struct {
    int x, y;
} Point;

typedef bool Grid[SIZE][SIZE];

void print_grid(Grid grid) {
    printf("POST-APOCALYPSE PERCOLATION SIMULATOR\n");
    printf("------------------------------------\n");
    printf("Size: %d x %d\n", SIZE, SIZE);
    printf("Radius: %d\n", RADIUS);
    printf("\n");

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", grid[i][j] ? '#' : '.');
        }
        printf("\n");
    }

    printf("\n");
}

bool is_valid_point(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

bool is_boundary(Grid grid, int x, int y) {
    return (x == 0 || x == SIZE - 1 || y == 0 || y == SIZE - 1);
}

bool site_is_open(Grid grid, int x, int y) {
    return grid[x][y];
}

int neighbors_count(Grid grid, int x, int y) {
    int count = 0;

    for (int i = -RADIUS; i <= RADIUS; ++i) {
        for (int j = -RADIUS; j <= RADIUS; ++j) {
            if (i == 0 && j == 0)
                continue;

            int nx = x + i, ny = y + j;

            if (!is_valid_point(nx, ny) || site_is_open(grid, nx, ny))
                ++count;
        }
    }

    return count;
}

void flood_fill(Grid grid, int x, int y) {
    grid[x][y] = true;

    for (int i = -RADIUS; i <= RADIUS; ++i) {
        for (int j = -RADIUS; j <= RADIUS; ++j) {
            if (is_valid_point(x + i, y + j) && !grid[x + i][y + j] && neighbors_count(grid, x + i, y + j) >= 2) {
                flood_fill(grid, x + i, y + j);
            }
        }
    }
}

void percolation_simulation(Grid grid) {
    srand(time(NULL));

    int x = rand() % SIZE, y = rand() % SIZE;

    if (is_boundary(grid, x, y)) {
        flood_fill(grid, x, y);
        print_grid(grid);
        printf("Percolation started at (%d, %d)\n", x, y);
    } else {
        percolation_simulation(grid);
    }
}

int main() {
    Grid grid = { false };

    percolation_simulation(grid);

    return 0;
}