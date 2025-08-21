//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10

int grid[HEIGHT][WIDTH];
int num_filled = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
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
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) return;
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_filled++;
    }
}

void simulate() {
    init_grid();
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (count_neighbors(x, y) == 0) {
            percolate(x, y);
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("Number of filled cells: %d\n", num_filled);
}

int main() {
    simulate();
    return 0;
}