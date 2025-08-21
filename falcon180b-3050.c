//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Cell;

Cell grid[100][100];
int n = 0;
int connected = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j].x = 0;
            grid[i][j].y = 0;
        }
    }
}

void addWater(int x, int y) {
    grid[x][y].x = 1;
}

void percolate(int x, int y) {
    if (x < 0 || x >= 100 || y < 0 || y >= 100)
        return;
    if (grid[x][y].x == 1) {
        n++;
        connected = 1;
    }
}

void update() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (grid[i][j].x == 1) {
                if (i > 0 && grid[i - 1][j].x == 0) {
                    addWater(i - 1, j);
                }
                if (j > 0 && grid[i][j - 1].x == 0) {
                    addWater(i, j - 1);
                }
                if (i < 99 && grid[i + 1][j].x == 0) {
                    addWater(i + 1, j);
                }
                if (j < 99 && grid[i][j + 1].x == 0) {
                    addWater(i, j + 1);
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (grid[i][j].x == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    int x = rand() % 100;
    int y = rand() % 100;
    addWater(x, y);
    while (!connected) {
        update();
        printGrid();
    }
    printf("Number of connected water cells: %d\n", n);
    return 0;
}