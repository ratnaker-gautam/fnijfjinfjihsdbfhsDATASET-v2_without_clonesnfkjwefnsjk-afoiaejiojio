//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define DROPS 1000
#define THRESHOLD 0.5

typedef struct {
    int x, y;
} Point;

typedef struct {
    int top, bottom;
} Cell;

Cell grid[WIDTH][HEIGHT];
int numDrops;
double dropProbability;

void initGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].top = -1;
            grid[i][j].bottom = -1;
        }
    }
}

void addDrop(int x, int y) {
    numDrops++;
    grid[x][y].top = 0;
}

void percolate(int x, int y) {
    if (y >= HEIGHT - 1) {
        return;
    }
    if (grid[x][y + 1].top == -1) {
        grid[x][y].bottom = 1;
        grid[x][y + 1].top = 1;
        percolate(x, y + 1);
    } else if (grid[x][y + 1].top == 1) {
        grid[x][y].bottom = 1;
    }
}

int main() {
    srand(time(NULL));
    dropProbability = (double)DROPS / (WIDTH * HEIGHT);
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (rand() % 100 < dropProbability * THRESHOLD) {
            addDrop(x, y);
        }
    }
    printf("Dropping %d drops with probability %.2f...\n", DROPS, dropProbability);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].top == 1) {
                percolate(i, j);
            }
        }
    }
    printf("Finished percolating %d drops.\n", numDrops);
    return 0;
}