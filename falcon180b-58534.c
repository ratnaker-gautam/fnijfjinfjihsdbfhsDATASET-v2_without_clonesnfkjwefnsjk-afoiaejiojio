//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 1000

typedef struct {
    int x, y;
} Cell;

Cell grid[SIZE][SIZE];

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j].x = 0;
            grid[i][j].y = 0;
        }
    }
}

void draw_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j].x == 1 && grid[i][j].y == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void drop(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }

    if (grid[x][y].x == 1 && grid[x][y].y == 0) {
        grid[x][y].y = 1;
        grid[x + 1][y].x = 1;
    } else if (grid[x][y].x == 0 && grid[x][y].y == 1) {
        grid[x][y].x = 1;
        grid[x][y + 1].y = 1;
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    int i, j;
    for (i = 0; i < SIZE; i++) {
        grid[i][0].y = 1;
        grid[i][SIZE - 1].y = 1;
    }
    for (j = 0; j < SIZE; j++) {
        grid[0][j].x = 1;
        grid[SIZE - 1][j].x = 1;
    }

    int drops = 0;
    while (drops < DROPS) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (grid[x][y].x == 0 && grid[x][y].y == 0) {
            grid[x][y].x = 1;
            drops++;
        }
    }

    draw_grid();

    return 0;
}