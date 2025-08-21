//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define SITE 3
#define BOTTOM 1
#define TOP 2
#define LEFT 4
#define RIGHT 8
#define FULL 15

int grid[HEIGHT][WIDTH];
int num_filled;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    num_filled = 0;
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == FULL) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH);
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (grid[x - 1][y] == FULL) {
        count++;
    }
    if (grid[x + 1][y] == FULL) {
        count++;
    }
    if (grid[x][y - 1] == FULL) {
        count++;
    }
    if (grid[x][y + 1] == FULL) {
        count++;
    }
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < num_filled; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        while (!is_valid(x, y)) {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        }
        if (count_neighbors(x, y) == 3) {
            grid[x][y] = FULL;
            num_filled++;
        }
    }
}

int main() {
    init();
    for (int i = 0; i < 10; i++) {
        percolate();
        draw();
        printf("\n");
        sleep(2);
    }
    return 0;
}