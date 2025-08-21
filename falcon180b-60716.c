//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Cell;

Cell grid[100][100];
int size = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j].x = rand() % 2;
            grid[i][j].y = rand() % 2;
            if (grid[i][j].x == 1 && grid[i][j].y == 1) {
                size++;
            }
        }
    }
    printf("Size of top cluster: %d\n", size);
}

int countAdj(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y].x == 1) {
        count++;
    }
    if (x < 99 && grid[x+1][y].x == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1].y == 1) {
        count++;
    }
    if (y < 99 && grid[x][y+1].y == 1) {
        count++;
    }
    return count;
}

void percolate() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (grid[i][j].x == 0 && grid[i][j].y == 0) {
                int count = countAdj(i, j);
                if (count == 3) {
                    grid[i][j].x = 1;
                    size++;
                }
            }
        }
    }
    printf("Size of top cluster: %d\n", size);
}

int main() {
    init();
    percolate();
    return 0;
}