//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int num_drops;
double porosity;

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
    if (x > 0 && grid[y][x-1] == 1) count++;
    if (x < COLS-1 && grid[y][x+1] == 1) count++;
    if (y > 0 && grid[y-1][x] == 1) count++;
    if (y < ROWS-1 && grid[y+1][x] == 1) count++;
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int neighbors = count_neighbors(j, i);
                if (neighbors == 1 && rand() % 2 == 0) {
                    grid[i][j] = 0;
                    num_drops--;
                }
            }
        }
    }
}

double get_porosity() {
    double total = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            total += grid[i][j] * (double)1 / (double)DROPS;
        }
    }
    porosity = 1 - total;
    return porosity;
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;
        add_drop(x, y);
    }
    percolate();
    printf("Porosity: %.2f\n", get_porosity());
    return 0;
}