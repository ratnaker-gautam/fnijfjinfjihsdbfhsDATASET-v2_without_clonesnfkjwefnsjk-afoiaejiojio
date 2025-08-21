//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 50
#define DROPS 1000
#define THRESHOLD 5

int grid[HEIGHT][WIDTH];
int num_drops;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[y][x] = 1;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (y > 0 && grid[y-1][x]) count++;
    if (y < HEIGHT-1 && grid[y+1][x]) count++;
    if (x > 0 && grid[y][x-1]) count++;
    if (x < WIDTH-1 && grid[y][x+1]) count++;
    return count;
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(j, i);
            if (neighbors >= THRESHOLD && grid[i][j] == 0) {
                grid[i][j] = 1;
                num_drops++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        add_drop(x, y);
    }
    percolate();
    printf("Number of drops: %d\n", num_drops);
    return 0;
}