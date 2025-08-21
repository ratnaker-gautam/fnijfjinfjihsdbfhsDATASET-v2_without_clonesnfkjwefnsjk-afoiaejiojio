//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

enum {
    EMPTY = 0,
    FULL = 1
};

void init(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void draw(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == FULL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == FULL) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int grid[ROWS][COLS]) {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == EMPTY) {
            grid[x][y] = FULL;
        }
    }
}

int main() {
    srand(time(NULL));
    int grid[ROWS][COLS] = {{0}};
    init(grid);

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == EMPTY) {
            grid[x][y] = FULL;
        }
    }

    while (1) {
        system("clear");
        draw(grid);
        printf("\nPress any key to percolate...\n");
        getchar();
        percolate(grid);
        draw(grid);
        usleep(100000);
    }

    return 0;
}