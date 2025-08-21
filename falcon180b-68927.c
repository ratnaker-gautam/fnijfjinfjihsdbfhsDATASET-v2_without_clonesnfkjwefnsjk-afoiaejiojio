//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_DROPS 10000

int grid[MAX_SIZE][MAX_SIZE];
int num_drops;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_drops = 0;
}

void draw_grid() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j]) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void drop(int x, int y) {
    int dx, dy;
    if (x - 1 >= 0 && grid[x - 1][y] == 1) {
        grid[x - 1][y] = 0;
        grid[x][y] = 1;
        num_drops++;
    }
    if (x + 1 < MAX_SIZE && grid[x + 1][y] == 1) {
        grid[x + 1][y] = 0;
        grid[x][y] = 1;
        num_drops++;
    }
    if (y - 1 >= 0 && grid[x][y - 1] == 1) {
        grid[x][y - 1] = 0;
        grid[x][y] = 1;
        num_drops++;
    }
    if (y + 1 < MAX_SIZE && grid[x][y + 1] == 1) {
        grid[x][y + 1] = 0;
        grid[x][y] = 1;
        num_drops++;
    }
}

int main() {
    int i, x, y;
    init_grid();
    for (i = 0; i < MAX_DROPS; i++) {
        x = rand() % MAX_SIZE;
        y = rand() % MAX_SIZE;
        if (grid[x][y] == 0) {
            drop(x, y);
        }
    }
    printf("Final grid:\n");
    draw_grid();
    printf("\nTotal drops: %d\n", num_drops);
    return 0;
}