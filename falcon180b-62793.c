//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS];
int num_drops = 0;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < COLS-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < ROWS-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int neighbors = count_neighbors(i, j);
                if (neighbors == 0) {
                    grid[i][j] = 0;
                }
            } else if (grid[i][j] == 0) {
                int neighbors = count_neighbors(i, j);
                if (neighbors >= 3) {
                    grid[i][j] = 1;
                    num_drops++;
                }
            }
        }
    }
}

int main() {
    init_grid();
    int i;
    for (i = 0; i < DROPS; i++) {
        percolate();
        draw_grid();
        printf("Drops: %d\n", num_drops);
    }
    return 0;
}