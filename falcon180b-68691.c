//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define DROPS 1000

int grid[HEIGHT][WIDTH];
int num_drops;

void init_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[y][x] = 1;
        num_drops++;
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (grid[y - 1][x] == 1) {
        count++;
    }
    if (grid[y + 1][x] == 1) {
        count++;
    }
    if (grid[y][x - 1] == 1) {
        count++;
    }
    if (grid[y][x + 1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_grid();
    int i;
    for (i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        add_drop(x, y);
    }
    print_grid();
    return 0;
}