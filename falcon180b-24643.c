//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3
#define FULL 1
#define EMPTY 0

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void addDrop() {
    int x, y;
    do {
        x = rand() % ROWS;
        y = rand() % COLS;
    } while (grid[x][y]!= EMPTY);

    grid[x][y] = FULL;
    numDrops++;
}

void percolate() {
    int x, y, dx, dy;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;

        if (grid[x][y] == FULL) {
            dx = (rand() % 2)? -1 : 1;
            dy = (rand() % 2)? -1 : 1;

            while (dx!= 0 || dy!= 0) {
                int nx = x + dx;
                int ny = y + dy;

                if (nx < 0 || nx >= ROWS || ny < 0 || ny >= COLS) {
                    break;
                }

                if (grid[nx][ny] == EMPTY) {
                    grid[nx][ny] = FULL;
                    numDrops++;
                } else if (grid[nx][ny] == FULL) {
                    grid[x][y] = EMPTY;
                }

                x = nx;
                y = ny;
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == FULL) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initGrid();

    for (int i = 0; i < DROPS; i++) {
        addDrop();
    }

    percolate();

    printGrid();

    printf("Total drops: %d\n", numDrops);

    return 0;
}