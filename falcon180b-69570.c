//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void percolate() {
    int x, y, dx, dy;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            dx = (rand() % 3) - 1;
            dy = (rand() % 3) - 1;
            while (x + dx >= 0 && x + dx < HEIGHT && y + dy >= 0 && y + dy < WIDTH && grid[x + dx][y + dy] == 0) {
                grid[x + dx][y + dy] = 1;
                x += dx;
                y += dy;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    percolate();
    print_grid();
    return 0;
}