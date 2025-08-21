//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000

int grid[ROWS][COLS];
int num_drops = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop() {
    int x = rand() % ROWS;
    int y = rand() % COLS;

    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_drops++;
    }
}

void percolate() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }

    if (count == 0) {
        printf("No more drops needed.\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < DROPS; i++) {
        drop();
    }

    percolate();

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}