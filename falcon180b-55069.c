//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 100
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int num_drops = 0;
double porosity = 1.0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[y][x] = 1;
    num_drops++;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[y][x - 1] == 1) count++;
    if (y > 0 && grid[y - 1][x] == 1) count++;
    if (x < COLS - 1 && grid[y][x + 1] == 1) count++;
    if (y < ROWS - 1 && grid[y + 1][x] == 1) count++;
    return count;
}

void percolate(int x, int y) {
    if (y == 0 || y == ROWS - 1 || x == 0 || x == COLS - 1) {
        return;
    }
    int neighbors = count_neighbors(x, y);
    if (neighbors == 0) {
        grid[y][x] = 0;
        porosity -= 1.0 / (double)DROPS;
    } else if (neighbors == 1 && rand() % 2 == 0) {
        grid[y][x] = 0;
        porosity -= 1.0 / (double)DROPS;
    } else if (neighbors >= 2) {
        grid[y][x] = 1;
        porosity += 1.0 / (double)DROPS;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;
        add_drop(x, y);
        percolate(x, y);
    }
    printf("Porosity: %.2f\n", porosity);
    return 0;
}