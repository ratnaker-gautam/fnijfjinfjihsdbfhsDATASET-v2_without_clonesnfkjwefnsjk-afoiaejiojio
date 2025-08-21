//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3
#define MAX_NEIGHBORS 5

typedef struct {
    int x, y;
    int neighbors[MAX_NEIGHBORS];
    int num_neighbors;
    int is_wet;
} Cell;

Cell grid[HEIGHT][WIDTH];
int drops_remaining;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].num_neighbors = 0;
            grid[i][j].is_wet = 0;
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][0].neighbors[0] = i * WIDTH + WIDTH - 1;
        grid[i][WIDTH - 1].neighbors[0] = i * WIDTH + 0;
    }
    for (int j = 0; j < WIDTH; j++) {
        grid[0][j].neighbors[0] = 0;
        grid[HEIGHT - 1][j].neighbors[0] = HEIGHT * WIDTH - WIDTH + j;
    }
}

void add_neighbor(Cell* cell, int neighbor_x, int neighbor_y) {
    if (cell->num_neighbors < MAX_NEIGHBORS) {
        cell->neighbors[cell->num_neighbors] = neighbor_x * WIDTH + neighbor_y;
        cell->num_neighbors++;
    }
}

void percolate(int x, int y) {
    grid[x][y].is_wet = 1;
    drops_remaining--;
    if (drops_remaining == 0) {
        printf("Percolation occurred at drop %d\n", DROPS - 1);
        exit(0);
    }
    for (int i = 0; i < grid[x][y].num_neighbors; i++) {
        int neighbor_x = grid[x][y].neighbors[i] / WIDTH;
        int neighbor_y = grid[x][y].neighbors[i] % WIDTH;
        if (grid[neighbor_x][neighbor_y].is_wet == 0 && grid[neighbor_x][neighbor_y].num_neighbors >= THRESHOLD) {
            grid[neighbor_x][neighbor_y].is_wet = 1;
        }
    }
}

void simulate_drops() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y].is_wet == 0) {
            grid[x][y].is_wet = 1;
            drops_remaining--;
        }
    }
}

int main() {
    init_grid();
    drops_remaining = DROPS;
    simulate_drops();
    printf("Percolation did not occur\n");
    return 0;
}