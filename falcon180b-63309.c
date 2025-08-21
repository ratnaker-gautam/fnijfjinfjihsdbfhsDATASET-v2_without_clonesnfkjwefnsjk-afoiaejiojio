//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops = 0;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display_grid() {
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

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                count = 0;
                if (i > 0 && grid[i - 1][j] == 1) {
                    count++;
                }
                if (i < HEIGHT - 1 && grid[i + 1][j] == 1) {
                    count++;
                }
                if (j > 0 && grid[i][j - 1] == 1) {
                    count++;
                }
                if (j < WIDTH - 1 && grid[i][j + 1] == 1) {
                    count++;
                }
                if (count < THRESHOLD) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void simulate() {
    int i, j;
    for (i = 0; i < DROPS; i++) {
        j = rand() % HEIGHT;
        if (grid[j][0] == 0) {
            grid[j][0] = 1;
        }
    }
}

int main() {
    init_grid();
    display_grid();
    simulate();
    percolate();
    display_grid();
    return 0;
}