//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SITE_SIZE 10
#define GRID_SIZE (SITE_SIZE * SITE_SIZE)

typedef struct {
    int x, y;
} point;

bool in_bounds(point p) {
    return p.x >= 0 && p.x < SITE_SIZE && p.y >= 0 && p.y < SITE_SIZE;
}

bool site_is_empty(int grid[GRID_SIZE], point p) {
    return grid[p.x * SITE_SIZE + p.y] == 0;
}

void print_grid(int grid[GRID_SIZE]) {
    int i, j;
    for (i = 0; i < SITE_SIZE; i++) {
        for (j = 0; j < SITE_SIZE; j++) {
            printf("%d ", grid[i * SITE_SIZE + j]);
        }
        printf("\n");
    }
}

void percolate(int grid[GRID_SIZE], point source) {
    int dx[4] = {-1, 0, 1, 1};
    int dy[4] = {-1, 1, 1, 0};
    int i;
    point p;

    grid[source.x * SITE_SIZE + source.y] = 1;

    for (i = 0; i < 4; i++) {
        p.x = source.x + dx[i];
        p.y = source.y + dy[i];
        if (in_bounds(p) && site_is_empty(grid, p)) {
            percolate(grid, p);
        }
    }
}

int main() {
    int grid[GRID_SIZE];
    int i, j;
    point source;

    srand(time(NULL));

    for (i = 0; i < GRID_SIZE; i++) {
        grid[i] = rand() % 2;
    }

    source.x = rand() % SITE_SIZE;
    source.y = rand() % SITE_SIZE;

    if (site_is_empty(grid, source)) {
        percolate(grid, source);
        print_grid(grid);
    } else {
        printf("Source site is not empty.\n");
    }

    return 0;
}