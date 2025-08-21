//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y]) count++;
    if (x < HEIGHT-1 && grid[x+1][y]) count++;
    if (y > 0 && grid[x][y-1]) count++;
    if (y < WIDTH-1 && grid[x][y+1]) count++;
    return count;
}

void percolate(int x, int y) {
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        drops--;
    }
}

void simulate() {
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1 && neighbors >= THRESHOLD) {
                percolate(i, j);
            }
        }
    }
    printf("Drops: %d\n", DROPS);
    printf("Threshold: %d\n", THRESHOLD);
    printf("Percolation: %d\n", drops);
}

int main() {
    simulate();
    return 0;
}