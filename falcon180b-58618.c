//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Cell;

Cell grid[100];
int num_cells = 0;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        grid[i].x = rand() % 2;
        grid[i].y = rand() % 2;
        num_cells++;
    }
}

void print_grid() {
    for (int i = 0; i < num_cells; i++) {
        if (grid[i].x == 1 && grid[i].y == 1) {
            printf("X");
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1].y == 1) {
        count++;
    }
    if (y > 0 && grid[x].y - 1 == 1) {
        count++;
    }
    if (x < num_cells - 1 && grid[x + 1].y == 1) {
        count++;
    }
    if (y < num_cells - 1 && grid[x].y + 1 == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < num_cells; i++) {
        x = rand() % num_cells;
        y = rand() % num_cells;
        if (grid[x].x == 0 && grid[x].y == 0) {
            grid[x].x = 1;
            grid[x].y = 1;
            num_cells++;
        }
    }
}

int main() {
    init_grid();
    print_grid();
    percolate();
    print_grid();
    return 0;
}