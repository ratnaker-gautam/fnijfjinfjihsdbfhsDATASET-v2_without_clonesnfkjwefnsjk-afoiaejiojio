//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int num_filled;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
    num_filled = 0;
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < HEIGHT-1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < WIDTH-1 && grid[x][y+1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; ++i) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 0 && count_neighbors(x, y) >= THRESHOLD) {
            grid[x][y] = 1;
            num_filled++;
        }
    }
}

int main() {
    init_grid();
    for (int i = 0; i < DROPS; ++i) {
        percolate();
    }
    draw_grid();
    printf("Percentage filled: %.2f%%\n", (float)num_filled / (HEIGHT * WIDTH) * 100);
    return 0;
}