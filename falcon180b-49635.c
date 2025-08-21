//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = -1;
        }
    }
    drops = 0;
}

void percolate() {
    int x = rand() % HEIGHT;
    int y = rand() % WIDTH;

    if (grid[x][y] == -1) {
        grid[x][y] = 1;
        drops++;
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == -1) {
                printf(".");
            } else if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf("%d", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();

    for (int i = 0; i < DROPS; i++) {
        percolate();
        print_grid();
    }

    printf("\nTotal drops: %d\n", drops);

    return 0;
}