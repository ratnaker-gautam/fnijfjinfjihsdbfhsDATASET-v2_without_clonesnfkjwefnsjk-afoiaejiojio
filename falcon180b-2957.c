//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000

int grid[SIZE][SIZE];
int drops;
int total_drops;
int top;
int bottom;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
    total_drops = 0;
    top = 0;
    bottom = SIZE - 1;
}

void draw() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0;
    }
    return 1;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (grid[x - 1][y] == 1) {
        count++;
    }
    if (grid[x + 1][y] == 1) {
        count++;
    }
    if (grid[x][y - 1] == 1) {
        count++;
    }
    if (grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int x, y;
    while (drops < DROPS) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 0 && check(x, y)) {
            grid[x][y] = 1;
            drops++;
        }
    }
}

int main() {
    init();
    percolate();
    draw();
    return 0;
}